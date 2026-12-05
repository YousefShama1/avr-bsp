/*********************************************/
/** Desc   : LCD private header file         */
/** Author : Yousef Ahmed Shama              */
/** Date   :17 Sep 2023                      */
/** Version: 1V                 			 */
/*********************************************/
#ifndef LCD_priv_h
#define LCD_priv_h
/*********************************************************************/
#define General                          0
#define Data_Sheet                       1 
/*********************************************************************/
#define LCD_4BIT_MODE                    0
#define LCD_8BIT_MODE                    1

#define LCD_OneLine                      0
#define LCD_TwoLine                      1

#define LCD_5X7                          0
#define LCD_5X11                         1

#define LCD_DISPLAY_OFF                  0
#define LCD_DISPLAY_ON                   1

#define LCD_CURSOR_OFF                   0
#define LCD_CURSOR_ON                    1

#define LCD_Blink_OFF                    0
#define LCD_Blink_ON                     1

#define LCD_Decrement_Mode               0
#define LCD_Increment_Mode               1

#define LCD_Display_Shift_Operation_OFF  0
#define LCD_Display_Shift_Operation_ON   1
/*********************************************************************/
typedef enum{CGRAM,PANEL}LCD_Adress;
typedef struct
{
	uint8 Low [4];
	uint8 High[4];
}tsgroup_8;

typedef union
{
	uint8 group[8];
	tsgroup_8 order;
}tuDataPinCfg;
typedef struct
{
	uint8 RS;
	uint8 RW;
	uint8 EN;
	tuDataPinCfg Data;
}tsPinCfg;
typedef struct
{
	uint8 Mode                 :1;
	uint8 lineNum              :1;
	uint8 Font                 :1;
	uint8 DisplayStatus        :1;
	uint8 CursorStatus         :1;
	uint8 BlinkStatus          :1;
	uint8 In_De_crementMode    :1;
	uint8 DsplyShftOprtionMode :1;
}tsInternalCfg;
typedef struct
{
	uint8 LCD_Length_of_panel;
	tsPinCfg PinCfg;
	tsInternalCfg InternalCfg;
}tsLcdCfg;
extern tsLcdCfg LcdCfg[MaxLcdNum];
/*********************************************************************/
/* Defined in LCD_cfg.c: the eight custom characters drawn into CGRAM at init. */
extern uint8 CGRAM_Data[8][8];

#endif