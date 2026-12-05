/*********************************************/
/** Desc   : LCD Configuration Code file     */
/** Author : Yousef Ahmed Shama              */
/** Date   :17 Oct 2023                      */
/** Version: 1.1V                 			 */
/*********************************************/
#include "STD_Types.h"
#include "LCD_cfg.h"
#include "LCD_priv.h"
/**                             Internal configuration                             **//*

****************************************************************************************
Mode                : LCD_4BIT_MODE                      LCD_8BIT_MODE                  

lineNum             : LCD_OneLine                        LCD_TwoLine                    

Font                : LCD_5X7                            LCD_5X11                       

DisplayStatus       : LCD_DISPLAY_OFF                    LCD_DISPLAY_ON                 

CursorStatus        : LCD_CURSOR_OFF                     LCD_CURSOR_ON                  

BlinkStatus         : LCD_Blink_OFF                      LCD_Blink_ON                   

In_De_crementMode   : LCD_Decrement_Mode                 LCD_Increment_Mode             

DsplyShftOprtionMode: LCD_Display_Shift_Operation_OFF    LCD_Display_Shift_Operation_ON
**************************************************************************************** 
/**************************************************************************************/
tsLcdCfg LcdCfg[MaxLcdNum]=
{
	/* cfg lcd 0*/
	{
		/*panel length*/
		16,
		/* Pin Connection*/
		{
			/*RS , RW ,En*/
			0    ,1   ,2  ,
			/*Data pins*/
			/*           D4 D5 D6 D7 */
			{.order={{},{18,19,20,21}}}
		}
		,
		/*internal cfg*/
		{
			LCD_4BIT_MODE                 ,
	        LCD_TwoLine                   ,
	        LCD_5X7                       ,
	        LCD_DISPLAY_ON                ,
	        LCD_CURSOR_OFF                ,
	        LCD_Blink_OFF                 ,
	        LCD_Increment_Mode            ,
	        LCD_Display_Shift_Operation_OFF
		}
	}
	/********************************************Models********************************************/
	/*
	,
	//cfg lcd 1
	{
		// Pin Connection
		{
			//RS ,RW  ,En ,
			3    ,4   ,5  ,
			//Data pins
			//        D0,D1,D2,D3   D4,D5,D6,D7
			{.order={{16,17,18,19},{20,21,22,23}}}
		}
		,
		//internal cfg
		{
			LCD_8BIT_MODE                 ,
	        LCD_OneLine                   ,
	        LCD_5X7                       ,
	        LCD_DISPLAY_ON                ,
	        LCD_CURSOR_OFF                ,
	        LCD_Blink_OFF                 ,
	        LCD_Increment_Mode            ,
	        LCD_Display_Shift_Operation_OFF
		}
	}
	*/
	/*
	,
	//cfg lcd 2
	{
		// Pin Connection
		{
			//RS ,RW  ,En ,
			3    ,4   ,5  ,
			//Data pins
			//       D0,D1,D2,D3,D4,D5,D6,D7
			{.group={16,17,18,19,20,21,22,23}}
		}
		,
		//internal cfg
		{
			LCD_8BIT_MODE                 ,
	        LCD_OneLine                   ,
	        LCD_5X7                       ,
	        LCD_DISPLAY_ON                ,
	        LCD_CURSOR_OFF                ,
	        LCD_Blink_OFF                 ,
	        LCD_Increment_Mode            ,
	        LCD_Display_Shift_Operation_OFF
		}
	}
	*/
};
uint8 CGRAM_Data[8][8]=
{
	{
		0b00001111,
		0b00001000,
	    0b11111111,
	    0b00000000,
	    0b00001000,
	    0b00001000,
	    0b00001000,
	    0b00001000,
	},
	{
		0b00000000,
		0b11000000,
	    0b0001000,
	    0b00000100,
	    0b00000010,
	    0b11111111,
	    0b00000000,
	    0b00000000,
	},
	{
		0b00000000,
		0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	},
	{
		0b00000000,
		0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	},
	{
		0b00000000,
		0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	},
	{
		0b00000000,
		0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	},
	{
		0b00000000,
		0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	},
	{
		0b00000000,
		0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	    0b00000000,
	}
};