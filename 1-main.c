/* demo: put something on the LCD
   two lines of text, one custom character drawn from CGRAM,
   and a digit that counts up twice a second */

#include <util/delay.h>
#include "STD_Types.h"
#include "DIO.h"
#include "LCD.h"

int main(void)
{
	uint8 count = 0;

	DIO_vidInit();
	LCD_vidInit_all();

	LCD_enuWriteData_InYX(0, 1, 1, (uint8 *)"Yousef Shama");
	LCD_enuGoTo_Line_Clmn(0, 1, 13);
	LCD_enuWriteCharFromCGRAM_IN_Cur_Pos(0, 1);

	LCD_enuWriteData_InYX(0, 2, 1, (uint8 *)"count: 0");

	while (1)
	{
		LCD_enuGoTo_Line_Clmn(0, 2, 8);
		LCD_enuWriteChar(0, (uint8)('0' + count));

		count++;
		if (count > 9)
			count = 0;

		_delay_ms(500);
	}

	return 0;
}
