# AVR board support package — DIO and an HD44780 LCD driver

Two layered drivers written in C for AVR, from an embedded course project in 2023. The point of the
repo is the layering: a pin-level DIO driver at the bottom, a character LCD driver on top of it, and
an application above that which never touches a register.

```
        application
             |
        LCD.h            <- HAL: "write this char at line 2, column 5"
             |
        LCD.c            <- HD44780 command set, timing, CGRAM
             |
        DIO.h            <- MCAL: "set pin 18 high"
             |
        DIO.c            <- DDRx / PORTx, ATmega32 register map
             |
          hardware
```

Every layer follows the same three rules:

1. **The layer above never sees a register or a pin number it did not ask for.** `LCD.c` calls
   `DIO_enuSetPinValue`, it does not touch `PORTB`.
2. **Every function returns `tenuErrorStatus`** (`E_OK`, `E_NOK`, `P_OUT_OF_RANGE`, `P_IS_NULL`).
   Failure is reported, never swallowed.
3. **Configuration is a table, not code.** Pin assignments and panel settings live in `*_cfg.c`.
   Changing the wiring means editing a table, not a driver.

## DIO — the MCAL layer

`src/DIO.c`, `src/DIO_cfg.c`, `inc/DIO*.h`

A pin driver for the ATmega32, covering all 32 pins as a single flat numbering (0–31) so the layer
above does not have to think in ports:

| pins | port |
| --- | --- |
| 0–7 | A |
| 8–15 | B |
| 16–23 | C |
| 24–31 | D |

It offers single pins, whole ports, arbitrary arrays of pins, and named groups of eight:

```c
tenuErrorStatus DIO_enuSetPinDir   (uint8 u8PinNumCpy, INPUT_OUTPUT enuPinDirCpy);
tenuErrorStatus DIO_enuSetPinValue (uint8 u8PinNumCpy, High_Low enuPinValueCpy);
tenuErrorStatus DIO_enuReadPinValue(uint8 u8PinNumCpy, High_Low *enuPtrPinValue);
tenuErrorStatus DIO_enuSet_PortValue(A_B_C_D enuPortName, uint8 u8PortvalueCpy);
tenuErrorStatus DIO_enuSetArray_of_binsValueBits(uint8 *array_of_bins, uint8 ArraySizeCpy, uint32 u32Bins_bitsCpy);
tenuErrorStatus DIO_enuSetPinGroupValueBits(group_of_8bins Group, range1_8 enuGroupSizeCpy, uint8 u8Group_bitsCpy);
/* ...and the direction / pull-up / read equivalents of each */
```

Every pin access checks its arguments first and returns `P_OUT_OF_RANGE` rather than writing to a
register that does not exist. `DIO_vidInit()` sets every port's direction in one go, from a
build-time table in `DIO_cfg.h` — a `conc()` macro assembles the eight per-pin settings into one
`DDRx` byte, and the same table decides whether an input pin gets its pull-up enabled.

`DIO_STD_Types.h` carries the register map itself (`PORTA` at `0x3B`, `TRISA` at `0x3A`, …), plus
bit-field structs so a single pin can be addressed as `PORTA3` instead of with a shift.

## LCD — the HAL layer

`src/LCD.c`, `src/LCD_cfg.c`, `inc/LCD*.h`

An HD44780 character LCD driver, around forty functions. It supports multiple displays at once:
every public call takes `uint8 u8LcdNumCpy` as an index into `LcdCfg[]`, and `MaxLcdNum` sets how
many exist. Each entry carries its own panel length, RS/RW/EN pins and data pins, in either
four-bit or eight-bit mode.

```c
tsLcdCfg LcdCfg[MaxLcdNum] =
{
    /* lcd 0 */
    {
        16,                                    /* panel length */
        {
            0, 1, 2,                           /* RS, RW, EN  */
            {.order = {{}, {18, 19, 20, 21}}}  /* D4..D7      */
        },
        {
            LCD_4BIT_MODE, LCD_TwoLine, LCD_5X7,
            LCD_DISPLAY_ON, LCD_CURSOR_OFF, LCD_Blink_OFF,
            LCD_Increment_Mode, LCD_Display_Shift_Operation_OFF
        }
    }
};
```

What the API covers:

| group | what it does |
| --- | --- |
| basic | init, send command, write char |
| read | address counter, busy flag, read char at the cursor or at (line, column) |
| control | display / cursor / blinking on-off, font size, move direction, line-2 enable |
| general | clear, return home, go to (line, column), current position, shift cursor, shift display |
| write | at the cursor, at (line, column), and the shifting variants of both |
| delete | delete n characters at the cursor or at (line, column) |
| display shift | write a string and animate it across the panel, n times or forever, at n ms per step |
| CGRAM | draw a custom character, draw one row of one, draw n of them, then write those custom characters to the panel |

`LCD_enuWaitBusyFlag` polls the panel instead of trusting a delay, for the cases where the timing is
tight enough to matter.

`Init_Mode` in `LCD_cfg.h` chooses between a standard init sequence (`General`) and the sequence
from the HD44780 datasheet, timing included (`Data_Sheet`).

## Build

Target is an ATmega32 at 8 MHz:

```sh
avr-gcc -mmcu=atmega32 -DF_CPU=8000000UL -Os -std=c99 \
        -Iinc -o lcd.elf main.c src/DIO.c src/DIO_cfg.c src/LCD.c src/LCD_cfg.c
```

`LCD.c` needs `<util/delay.h>` from AVR-libc.

## Demo

`main.c` is the smallest thing that shows the driver working. It initialises DIO and the panel,
writes two lines of text, puts one of the custom characters from CGRAM on the first line, and
counts a digit up twice a second on the second:

```c
DIO_vidInit();
LCD_vidInit_all();

LCD_enuWriteData_InYX(0, 1, 1, (uint8 *)"Yousef Shama");
LCD_enuGoTo_Line_Clmn(0, 1, 13);
LCD_enuWriteCharFromCGRAM_IN_Cur_Pos(0, 1);
```

Note the shape of the calls: the first argument is always which display, line and column are
1-based, and every one of them returns a status. That is the whole interface from the application's
side.

## Notes

`LCD_enuWriteCharFromCGRAM_IN_Cur_Pos` and `LCD_enuWriteWriteCharFromCGRAM_InYX` wrote the slot
number into the panel instead of the character code, so a custom character never appeared. Both now
write `slot + 7`, which is where CGRAM characters 1–8 live in the panel's character codes 8–15.
Found while writing the demo.

## Verification

I do not have the board or an AVR toolchain in front of me any more, so what I can say honestly is
that every translation unit, `main.c` included, passes a strict C99 syntax check against a stubbed
`<util/delay.h>`, and that the interface between the two layers type-checks. Nothing here has been
run on hardware since 2023.

## What I'd change now

- **Fix the naming.** The API grew organically: `LCD_enuWriteChar` sits next to
  `LCD_write_IN_Cur_PosWithShftCurentPosData`, and one function is spelled
  `LCD_enuWriteWriteCharFromCGRAM_InYX`. One convention everywhere would make the header half as
  long to read.
- **`DIO_enuReadPinValue` takes `High_Low *`, but `LCD.c` passes a `uint8 *`.** Same size, same
  representation, and it works — but it is a type error the compiler is right to complain about.
- **Split `LCD.c`.** 667 lines in one file is one file too few; the CGRAM drawing and the
  shift-animation code separate cleanly.
- **The animation functions belong above the driver.** `LCD_ShiftDisplayedData_write` takes a
  milliseconds argument and busy-waits on it. That is a display-effects concern, not a panel one.
- **The register map is hardcoded to the ATmega32.** A `#include <avr/io.h>` and a target guard
  would let it build for other parts.
