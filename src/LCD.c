/*********************************************/
/** Desc   : LCD Interface Code file         */
/** Author : Yousef Ahmed Shama              */
/** Date   :10 Oct 2023                      */
/** Version: 1.1V                 			 */
/*********************************************/
#include <util/delay.h>
#include "STD_Types.h"
#include "BIT_Math.h"
#include "DIO.h"
#include "LCD.h"
#include "LCD_cfg.h"
#include "LCD_priv.h"
/******************************************************************************/
LCD_Adress AC_Place=PANEL;
uint8 CurrentPosition=1;
/******************************************************************************/
void LCD_vidInit_all(void)
{
	uint8 localcounter;
	for(localcounter=0;localcounter<MaxLcdNum;localcounter++)
	{
		LCD_vidInit(localcounter);
	}
}
tenuErrorStatus LCD_vidInit(uint8 u8LcdNumCpy)
{
	uint8 u8cmd;
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	if(u8LcdNumCpy<MaxLcdNum)
	{
		errorstatus=E_OK;
		_delay_ms(30);
	    u8cmd=0x20|LcdCfg[u8LcdNumCpy].InternalCfg.Mode<<4|LcdCfg[u8LcdNumCpy].InternalCfg.lineNum<<3
	    |LcdCfg[u8LcdNumCpy].InternalCfg.Font<<2;
	    if(LcdCfg[u8LcdNumCpy].InternalCfg.Mode==LCD_4BIT_MODE)
	    {
	    	#if Init_Mode == Data_Sheet
	    	DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
	    	DIO_enuSetArray_of_binsValueBits (LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,4,0x02);
	    	_delay_us(1);
	    	DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
	    	#else
	    	LCD_enuSendCmd(u8LcdNumCpy,0x33);
	    	LCD_enuSendCmd(u8LcdNumCpy,0x32);
	    	#endif
	    }
	    LCD_enuSendCmd(u8LcdNumCpy,u8cmd);
	    u8cmd=0x08|LcdCfg[u8LcdNumCpy].InternalCfg.DisplayStatus<<2 |
	    LcdCfg[u8LcdNumCpy].InternalCfg.CursorStatus<<1 |LcdCfg[u8LcdNumCpy].InternalCfg.BlinkStatus;
	    LCD_enuSendCmd(u8LcdNumCpy,u8cmd);
	    LCD_enuSendCmd(u8LcdNumCpy,0x01);
	    u8cmd=0x04|LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode<<1 |
	    LcdCfg[u8LcdNumCpy].InternalCfg.DsplyShftOprtionMode;
	    LCD_enuSendCmd(u8LcdNumCpy,u8cmd);
		LCD_Draw_n_Chars_InCGRAM(u8LcdNumCpy,8,1,CGRAM_Data);
	}
	return errorstatus;
}

tenuErrorStatus LCD_enuWriteChar(uint8 u8LcdNumCpy , uint8 u8CharCpy)
{
	uint8 *Localptr=LcdCfg[u8LcdNumCpy].PinCfg.Data.order.Low;
	tenuErrorStatus errorstatus=E_OK;
	if(u8LcdNumCpy>=MaxLcdNum)
		errorstatus=P_OUT_OF_RANGE;
	else
	{
		LCD_enuWaitBusyFlag(u8LcdNumCpy );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RS,High );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RW,Low );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
	    DIO_enuSetArray_of_binsValueBits (LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,4,u8CharCpy>>4);
		if(LcdCfg[u8LcdNumCpy].InternalCfg.Mode==LCD_4BIT_MODE)
		{
			Localptr=LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High;
			_delay_us(1);
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
		}
	    DIO_enuSetArray_of_binsValueBits (Localptr,4,u8CharCpy);
	    _delay_us(1);
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
	}
    return errorstatus;	
}

tenuErrorStatus LCD_enuSendCmd  (uint8 u8LcdNumCpy , uint8 u8CmdCpy )
{
	uint8 *Localptr=LcdCfg[u8LcdNumCpy].PinCfg.Data.order.Low;
	tenuErrorStatus errorstatus=E_OK;
	if(u8LcdNumCpy>=MaxLcdNum)
		errorstatus=P_OUT_OF_RANGE;
	else
	{
		LCD_enuWaitBusyFlag(u8LcdNumCpy );
		DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RS,Low );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RW,Low );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
	    DIO_enuSetArray_of_binsValueBits (LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,4,u8CmdCpy>>4);
		if(LcdCfg[u8LcdNumCpy].InternalCfg.Mode==LCD_4BIT_MODE)
		{
			Localptr=LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High;
			_delay_us(1);
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
		} 
	    DIO_enuSetArray_of_binsValueBits (Localptr,4,u8CmdCpy);
	    _delay_us(1);
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);	
	}
	return errorstatus;
}

tenuErrorStatus LCD_enuRead_address_counter(uint8 u8LcdNumCpy , uint8 *u8pAdress_counter)
{
	uint8 *Localptr=LcdCfg[u8LcdNumCpy].PinCfg.Data.order.Low;
	uint32 localcpy,localcpy2;
	tenuErrorStatus errorstatus=E_OK;
	if(u8LcdNumCpy>=MaxLcdNum)
		errorstatus=P_OUT_OF_RANGE;
	else
	{
		DIO_enuSetArray_of_binsDirBits(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,3,0);
		LCD_enuWaitBusyFlag(u8LcdNumCpy );
		DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RS,Low );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RW,High );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
		_delay_us(1);
		DIO_enuReadArray_of_binsValueBits(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,3,&localcpy);
		if(LcdCfg[u8LcdNumCpy].InternalCfg.Mode==LCD_4BIT_MODE)
		{
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
			Localptr=LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High;
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
			_delay_us(1);
		} 
		DIO_enuSetArray_of_binsDirBits(Localptr,4,0);
		DIO_enuReadArray_of_binsValueBits(Localptr,4,&localcpy2);
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
		*u8pAdress_counter=localcpy<<4;
		*u8pAdress_counter|=localcpy2;
		DIO_enuSetArray_of_binsDirBits(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,4,0xff);
		DIO_enuSetArray_of_binsDirBits(Localptr,4,0xff);
	}
	return errorstatus;
}
tenuErrorStatus LCD_enuRead_BusyFlag(uint8 u8LcdNumCpy , uint8 *u8Busyflag)
{
	tenuErrorStatus errorstatus=E_OK;
	if(u8LcdNumCpy>=MaxLcdNum)
		errorstatus=P_OUT_OF_RANGE;
	else
	{
		DIO_enuSetPinDir(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High[3],INPUT);
		DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RS,Low );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RW,High );
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
		_delay_us(1);
		DIO_enuReadPinValue(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High[3] ,u8Busyflag);
		if(LcdCfg[u8LcdNumCpy].InternalCfg.Mode==LCD_4BIT_MODE)
		{
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
		} 
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
		DIO_enuSetPinDir(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High[3],OUTPUT);
	}
	return errorstatus;
}
tenuErrorStatus LCD_enuWaitBusyFlag(uint8 u8LcdNumCpy )
{
	tenuErrorStatus errorstatus;
	uint8 u8BusyFlag=1;
	errorstatus=LCD_enuRead_BusyFlag(u8LcdNumCpy , &u8BusyFlag);
	while(u8BusyFlag)
		LCD_enuRead_BusyFlag(u8LcdNumCpy , &u8BusyFlag);
	return errorstatus;
}
tenuErrorStatus LCD_enuReadChar(uint8 u8LcdNumCpy , uint8 *u8ReadedChar)
{
	uint8 *Localptr=LcdCfg[u8LcdNumCpy].PinCfg.Data.order.Low;
	uint32 localcpy,localcpy2;
	tenuErrorStatus errorstatus=E_OK;
	if(u8LcdNumCpy>=MaxLcdNum)
		errorstatus=P_OUT_OF_RANGE;
	else
	{
		DIO_enuSetArray_of_binsDirBits(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,4,0);
		LCD_enuWaitBusyFlag(u8LcdNumCpy );
		DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RS,High);
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.RW,High);
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
		_delay_us(1);
		DIO_enuReadArray_of_binsValueBits(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,4,&localcpy);
		if(LcdCfg[u8LcdNumCpy].InternalCfg.Mode==LCD_4BIT_MODE)
		{
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
			Localptr=LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High;
			DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,High);
			_delay_us(1);
		} 
		DIO_enuSetArray_of_binsDirBits(Localptr,4,0);
		DIO_enuReadArray_of_binsValueBits(Localptr,4,&localcpy2);
	    DIO_enuSetPinValue(LcdCfg[u8LcdNumCpy].PinCfg.EN,Low);
		*u8ReadedChar=localcpy<<4;
		*u8ReadedChar|=localcpy2;
		DIO_enuSetArray_of_binsDirBits(LcdCfg[u8LcdNumCpy].PinCfg.Data.order.High,4,0xff);
		DIO_enuSetArray_of_binsDirBits(Localptr,4,0xff);
	}
	return errorstatus;
}

tenuErrorStatus LCD_enuReadChar_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, uint8 *u8ReadedChar)
{
	tenuErrorStatus errorstatus;
	errorstatus=LCD_enuGoTo_Line_Clmn(u8LcdNumCpy,u8LcdLineNumCpy,u8LcdClmnNumCpy);
	errorstatus?:LCD_enuReadChar(u8LcdNumCpy ,u8ReadedChar);
	return errorstatus;
}
tenuErrorStatus LCD_enuReadData(uint8 u8LcdNumCpy,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnStartCpy,uint8 u8LcdClmnEndCpy,uint8 *u8ReadedData)
{
	tenuErrorStatus errorstatus;
	uint8 localcounter;
	for(localcounter=u8LcdClmnStartCpy;localcounter<=u8LcdClmnEndCpy;localcounter++)
	{
		errorstatus=LCD_enuReadChar_InYX(u8LcdNumCpy ,u8LcdLineNumCpy,localcounter,&u8ReadedData[localcounter-u8LcdClmnStartCpy]);
	}
	return errorstatus;
}
/******************************************************************************/
tenuErrorStatus LCD_enuWriteData_IN_Cur_Pos(uint8 u8LcdNumCpy ,uint8 *pu8Char)
{
	tenuErrorStatus errorstatus;
	uint8 localCurrentPosition,localcpy;
	LCD_get_PanelCurentPosition(u8LcdNumCpy,&localCurrentPosition);
	if(LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode)
		localcpy=localCurrentPosition%64;
	else
		localcpy=1+LcdCfg[u8LcdNumCpy].LCD_Length_of_panel-(localCurrentPosition%64);
	
	errorstatus=LCD_enuWriteData_InYX(u8LcdNumCpy ,1+(localCurrentPosition)/65,localcpy,pu8Char);
	return errorstatus;
}
tenuErrorStatus LCD_enuWriteData_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, uint8 *pu8Char)
{
	tenuErrorStatus errorstatus;
	uint8 localcounter;
	errorstatus=LCD_enuGoTo_Line_Clmn(u8LcdNumCpy,u8LcdLineNumCpy,u8LcdClmnNumCpy);
	if(errorstatus==E_OK)
	{
		AC_Place=PANEL;
		for(localcounter=0;pu8Char[localcounter]&&localcounter<=40&&(u8LcdClmnNumCpy+localcounter)<64;localcounter++)
			LCD_enuWriteChar(u8LcdNumCpy ,pu8Char[localcounter]);
	}
	return errorstatus;
}
tenuErrorStatus LCD_enuGoTo_Line_Clmn(uint8 u8LcdNumCpy,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy)
{
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	if(u8LcdClmnNumCpy<=40&&u8LcdClmnNumCpy>0)
	{
		LCD_enuSendCmd  (u8LcdNumCpy,0x04|LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode<<1);
		if(u8LcdLineNumCpy==1)
			errorstatus=LCD_enuSendCmd(u8LcdNumCpy ,LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode?(0x7f+u8LcdClmnNumCpy):(0x80+LcdCfg[u8LcdNumCpy].LCD_Length_of_panel-u8LcdClmnNumCpy));
	    else if(u8LcdLineNumCpy==2)
			errorstatus=LCD_enuSendCmd(u8LcdNumCpy ,LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode?(0xbf+u8LcdClmnNumCpy):(0xc0+LcdCfg[u8LcdNumCpy].LCD_Length_of_panel-u8LcdClmnNumCpy));
		if(errorstatus==E_OK)
			AC_Place=PANEL;
	}
	return errorstatus;
}
tenuErrorStatus LCD_Clear(uint8 u8LcdNumCpy)
{
	tenuErrorStatus errorstatus;
	errorstatus=LCD_enuSendCmd  (u8LcdNumCpy ,0x01);
	LCD_enuGoTo_Line_Clmn(u8LcdNumCpy,1,1);
	return errorstatus;
}
tenuErrorStatus LCD_ReturnHome(uint8 u8LcdNumCpy)
{
	tenuErrorStatus errorstatus;
	errorstatus=LCD_enuSendCmd  (u8LcdNumCpy ,0x02);
	LCD_enuGoTo_Line_Clmn(u8LcdNumCpy,1,1);
	return errorstatus;
}
/******************************************************************************/
tenuErrorStatus LCD_enable_ShiftDisplay (uint8 u8LcdNumCpy)
{
	tenuErrorStatus errorstatus;
	LcdCfg[u8LcdNumCpy].InternalCfg.DsplyShftOprtionMode=1;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy ,0x05|LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode<<1);
	return errorstatus;
}

tenuErrorStatus LCD_disable_ShiftDisplay(uint8 u8LcdNumCpy)
{
	tenuErrorStatus errorstatus;
	LcdCfg[u8LcdNumCpy].InternalCfg.DsplyShftOprtionMode=0;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy ,0x04|LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode<<1);
	return errorstatus;
}

tenuErrorStatus LCD_Display_ON_OFF (uint8 u8LcdNumCpy,ON_OFF enuDisplayCpy )
{
	uint8 u8cmd;
	tenuErrorStatus errorstatus;
	LcdCfg[u8LcdNumCpy].InternalCfg.DisplayStatus=enuDisplayCpy;
	u8cmd=0x08|LcdCfg[u8LcdNumCpy].InternalCfg.DisplayStatus<<2 |
	LcdCfg[u8LcdNumCpy].InternalCfg.CursorStatus<<1 |LcdCfg[u8LcdNumCpy].InternalCfg.BlinkStatus;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy,u8cmd);
	return errorstatus;
}

tenuErrorStatus LCD_Cursor_ON_OFF  (uint8 u8LcdNumCpy,ON_OFF enuCursorCpy  )
{
	uint8 u8cmd;
	tenuErrorStatus errorstatus;
	LcdCfg[u8LcdNumCpy].InternalCfg.CursorStatus=enuCursorCpy;
	u8cmd=0x08|LcdCfg[u8LcdNumCpy].InternalCfg.DisplayStatus<<2 |
	LcdCfg[u8LcdNumCpy].InternalCfg.CursorStatus<<1 |LcdCfg[u8LcdNumCpy].InternalCfg.BlinkStatus;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy,u8cmd);
	return errorstatus;
}

tenuErrorStatus LCD_Blinking_ON_OFF(uint8 u8LcdNumCpy,ON_OFF enuBlinkingCpy)
{
	uint8 u8cmd;
	tenuErrorStatus errorstatus;
	LcdCfg[u8LcdNumCpy].InternalCfg.BlinkStatus=enuBlinkingCpy;
	u8cmd=0x08|LcdCfg[u8LcdNumCpy].InternalCfg.DisplayStatus<<2 |
	LcdCfg[u8LcdNumCpy].InternalCfg.CursorStatus<<1 |LcdCfg[u8LcdNumCpy].InternalCfg.BlinkStatus;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy,u8cmd);
	return errorstatus;
}

tenuErrorStatus LCD_set_cursor_MoveDir(uint8 u8LcdNumCpy,INC_DEC enuModeCpy )
{
	tenuErrorStatus errorstatus;
	uint8 u8cmd;
	LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode=enuModeCpy;
	u8cmd=0x04|LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode<<1 |
	LcdCfg[u8LcdNumCpy].InternalCfg.DsplyShftOprtionMode;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy ,u8cmd);
	return errorstatus;
}

tenuErrorStatus LCD_SetFont(uint8 u8LcdNumCpy,LARGE_SMALL enuFontSizeCpy)
{
	tenuErrorStatus errorstatus;
	uint8 u8cmd;
	LcdCfg[u8LcdNumCpy].InternalCfg.Font=enuFontSizeCpy;
	u8cmd=0x20|LcdCfg[u8LcdNumCpy].InternalCfg.Mode<<4|LcdCfg[u8LcdNumCpy].InternalCfg.lineNum<<3
	|LcdCfg[u8LcdNumCpy].InternalCfg.Font<<2;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy ,u8cmd);
	return errorstatus;
}

tenuErrorStatus LCD_activate_deactivate_line2(uint8 u8LcdNumCpy,activate_deactivate enuline2_activationCpy)
{
	tenuErrorStatus errorstatus;
	uint8 u8cmd;
	LcdCfg[u8LcdNumCpy].InternalCfg.lineNum=enuline2_activationCpy;
	u8cmd=0x20|LcdCfg[u8LcdNumCpy].InternalCfg.Mode<<4|LcdCfg[u8LcdNumCpy].InternalCfg.lineNum<<3
	|LcdCfg[u8LcdNumCpy].InternalCfg.Font<<2;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy ,u8cmd);
	return errorstatus;
}

tenuErrorStatus LCD_Display_Cursor_Blinking_ON_OFF(uint8 u8LcdNumCpy,ON_OFF enuDisplayCpy,ON_OFF enuCursorCpy,ON_OFF enuBlinkingCpy)
{
	uint8 u8cmd;
	tenuErrorStatus errorstatus;
	LcdCfg[u8LcdNumCpy].InternalCfg.DisplayStatus=enuDisplayCpy;
	LcdCfg[u8LcdNumCpy].InternalCfg.CursorStatus=enuCursorCpy;
	LcdCfg[u8LcdNumCpy].InternalCfg.BlinkStatus=enuBlinkingCpy;
	u8cmd=0x08|LcdCfg[u8LcdNumCpy].InternalCfg.DisplayStatus<<2 |
	LcdCfg[u8LcdNumCpy].InternalCfg.CursorStatus<<1 |LcdCfg[u8LcdNumCpy].InternalCfg.BlinkStatus;
	errorstatus=LCD_enuSendCmd(u8LcdNumCpy,u8cmd);
	return errorstatus;
}

/******************************************************************************/
tenuErrorStatus LCD_get_PanelCurentPosition(uint8 u8LcdNumCpy,uint8 *pu8PanelCurentPositionCpy)
{
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	if(u8LcdNumCpy<MaxLcdNum&&AC_Place==CGRAM)
	{
		errorstatus=E_OK;
		*pu8PanelCurentPositionCpy=CurrentPosition;
	}
	else if(AC_Place==PANEL)
	{
		errorstatus=LCD_enuRead_address_counter(u8LcdNumCpy ,pu8PanelCurentPositionCpy);
		(*pu8PanelCurentPositionCpy)++;
	}
	return errorstatus;
}
/******************************************************************************/
tenuErrorStatus LCD_deleteCurentPositionChars(uint8 u8LcdNumCpy,uint8 u8NumOfCharsToDeleteCpy)
{
	tenuErrorStatus errorstatus;
	uint8 localCurrentPosition;
	LCD_get_PanelCurentPosition(u8LcdNumCpy,&localCurrentPosition);
	errorstatus=LCD_deleteChars_InYX(u8LcdNumCpy ,1+(localCurrentPosition)/65,localCurrentPosition%65,u8NumOfCharsToDeleteCpy);
	return errorstatus;
}
tenuErrorStatus LCD_deleteChars_InYX(uint8 u8LcdNumCpy,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy,uint8 u8NumOfCharsToDeleteCpy)
{
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	uint8 localcounter;
	uint8 localTemArayReading[64]={0};
	if(u8LcdLineNumCpy<=64)
	{
		if(u8LcdLineNumCpy<64)
	    {
	    	LCD_enuReadData(u8LcdNumCpy,u8LcdLineNumCpy,u8LcdClmnNumCpy+1,64,localTemArayReading);
	    }
		if(u8NumOfCharsToDeleteCpy>u8LcdClmnNumCpy)
			u8NumOfCharsToDeleteCpy=u8LcdClmnNumCpy;
		errorstatus=LCD_enuGoTo_Line_Clmn(u8LcdNumCpy,u8LcdLineNumCpy,(u8LcdClmnNumCpy-u8NumOfCharsToDeleteCpy+1));
	    for(localcounter=0;localcounter<u8NumOfCharsToDeleteCpy||localTemArayReading[localcounter];localcounter++)
	    	LCD_enuWriteChar(u8LcdNumCpy,localTemArayReading[localcounter]?localTemArayReading[localcounter]:' ');
	    LCD_enuGoTo_Line_Clmn(u8LcdNumCpy,u8LcdLineNumCpy,(1+u8LcdClmnNumCpy-u8NumOfCharsToDeleteCpy));	
	    	
	}
	return errorstatus;
}

tenuErrorStatus LCD_writeWithShftCurentPosData_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, uint8 *pu8Char)
{
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	uint8 localcounter=0;
	uint8 localTemArayReading[64]={0};
	while(pu8Char[localcounter])
		localcounter++;
	if(u8LcdClmnNumCpy<=64)
	{
		if(u8LcdClmnNumCpy<64)
	    {
	    	LCD_enuReadData(u8LcdNumCpy,u8LcdLineNumCpy,u8LcdClmnNumCpy,64,localTemArayReading);
	    }
		errorstatus=LCD_enuWriteData_InYX(u8LcdNumCpy ,u8LcdLineNumCpy,u8LcdClmnNumCpy,pu8Char);
		LCD_enuWriteData_IN_Cur_Pos(u8LcdNumCpy,localTemArayReading);
	    LCD_enuGoTo_Line_Clmn(u8LcdNumCpy,u8LcdLineNumCpy,(u8LcdClmnNumCpy+localcounter));		
	}
	return errorstatus;
}

tenuErrorStatus LCD_write_IN_Cur_PosWithShftCurentPosData(uint8 u8LcdNumCpy ,uint8 *pu8Char)
{
	tenuErrorStatus errorstatus;
	uint8 localCurrentPosition,localcpy;
	LCD_get_PanelCurentPosition(u8LcdNumCpy,&localCurrentPosition);
	if(LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode)
		localcpy=localCurrentPosition%64;
	else
		localcpy=1+LcdCfg[u8LcdNumCpy].LCD_Length_of_panel-(localCurrentPosition%64);
	errorstatus=LCD_writeWithShftCurentPosData_InYX(u8LcdNumCpy ,1+(localCurrentPosition)/65,localcpy,pu8Char);
	return errorstatus;
}

tenuErrorStatus LCD_Cursor_shift (uint8 u8LcdNumCpy,uint8 u8NumOfShiftCpy,RIGHT_LEFT enuShiftDirCpy)
{
	tenuErrorStatus errorstatus;
	errorstatus=LCD_shift(u8LcdNumCpy,Cursor,u8NumOfShiftCpy,enuShiftDirCpy);
	return errorstatus;
}
tenuErrorStatus LCD_Display_shift(uint8 u8LcdNumCpy,uint8 u8NumOfShiftCpy,RIGHT_LEFT enuShiftDirCpy)
{
	tenuErrorStatus errorstatus;
	errorstatus=LCD_shift(u8LcdNumCpy,Display,u8NumOfShiftCpy,enuShiftDirCpy);
	return errorstatus;
}

tenuErrorStatus LCD_shift(uint8 u8LcdNumCpy,Display_Cursor enuShiftType,uint8 u8NumOfShiftCpy,RIGHT_LEFT enuShiftDirCpy)
{
	tenuErrorStatus errorstatus;
	uint8 localA_C,localcounter;
	if(enuShiftDirCpy==RIGHT)
	{
		errorstatus=LCD_enuRead_address_counter(u8LcdNumCpy ,&localA_C);
		for(localcounter=0;localA_C<(63+64*AC_Place)&&localcounter<u8NumOfShiftCpy;localcounter++)
		{
			LCD_enuSendCmd(u8LcdNumCpy ,0x10|(enuShiftDirCpy<<2)|(enuShiftType<<3));
			LCD_enuRead_address_counter(u8LcdNumCpy ,&localA_C);
		}
	}
			
	else if(enuShiftDirCpy==LEFT)
	{
		errorstatus=LCD_enuRead_address_counter(u8LcdNumCpy ,&localA_C);
		for(localcounter=0;localA_C>0&&localcounter<u8NumOfShiftCpy;localcounter++)
		{
			LCD_enuSendCmd(u8LcdNumCpy ,0x10|(enuShiftDirCpy<<2)|(enuShiftType<<3));
			LCD_enuRead_address_counter(u8LcdNumCpy ,&localA_C);
		}
	}
	return errorstatus;
}

tenuErrorStatus LCD_ShiftDisplayedData_write(uint8 u8LcdNumCpy,uint8 u8NumOfTimesToDisplayCpy,uint8 u8TimeBetweenMovesIn_msCpy,uint8 *pu8DataToDisplay)
{
	tenuErrorStatus errorstatus;
	uint8 localcounter,localcounter3,u8cmd=0x1c^(LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode<<2);
	uint8 localcounter2;
	LCD_enable_ShiftDisplay (u8LcdNumCpy);
	errorstatus=LCD_Clear(u8LcdNumCpy);
	for(localcounter2=0;localcounter2<u8NumOfTimesToDisplayCpy;localcounter2++)
	{
		localcounter3=0;
		LCD_Display_ON_OFF(u8LcdNumCpy,OFF);
		if(LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode==0)
			LCD_enuSendCmd(u8LcdNumCpy ,0xa7);
		for(localcounter=0;localcounter<40&&pu8DataToDisplay[localcounter];localcounter++)
	    {
	    	LCD_enuWriteChar(u8LcdNumCpy ,pu8DataToDisplay[localcounter]);
	    }
		if(LcdCfg[u8LcdNumCpy].InternalCfg.In_De_crementMode==0)
		{
			for(;localcounter3<24;localcounter3++)
		    {
		    	LCD_enuSendCmd(u8LcdNumCpy ,0x18);
		    }
		}
		LCD_Display_ON_OFF(u8LcdNumCpy,ON);
	    _delay_ms(u8TimeBetweenMovesIn_msCpy);
	    for(;localcounter>1&&localcounter3<48;localcounter--,localcounter3++)
	    {
	    	LCD_enuSendCmd(u8LcdNumCpy ,u8cmd);
			_delay_ms(u8TimeBetweenMovesIn_msCpy);
	    }
		LCD_Clear(u8LcdNumCpy);
		_delay_ms(u8TimeBetweenMovesIn_msCpy);	
	}
	LCD_disable_ShiftDisplay(u8LcdNumCpy);
	return errorstatus;
}

tenuErrorStatus LCD_alwaysShiftDisplayedData_write(uint8 u8LcdNumCpy,uint8 u8TimeBetweenMovesIn_msCpy,uint8 *pu8DataToDisplay)
{
	tenuErrorStatus errorstatus=E_OK;
	while(errorstatus==E_OK)
	{
		errorstatus=LCD_ShiftDisplayedData_write(u8LcdNumCpy,1,u8TimeBetweenMovesIn_msCpy,pu8DataToDisplay);
	}
	return errorstatus;
}

tenuErrorStatus LCD_DrawCharLine_InCGRAM(uint8 u8LcdNumCpy,from1to8 tuDDRAM_LocationCpy,from1to8 tuLineNumCpy,uint8 u8CharLineDrawingCpy)
{
	tenuErrorStatus errorstatus;
	tuDDRAM_LocationCpy--;
	tuLineNumCpy--;
	if(u8LcdNumCpy>=MaxLcdNum||tuDDRAM_LocationCpy>7||tuLineNumCpy>7)
		errorstatus=P_OUT_OF_RANGE;
	else
	{
		if(AC_Place==PANEL)
		{
			LCD_get_PanelCurentPosition(u8LcdNumCpy,&CurrentPosition);
		    AC_Place=CGRAM;
		}
		LCD_enuSendCmd(u8LcdNumCpy ,0x40+8*tuDDRAM_LocationCpy+tuLineNumCpy);
		LCD_enuWriteChar(u8LcdNumCpy ,u8CharLineDrawingCpy);	
	}
	return errorstatus;
}

tenuErrorStatus LCD_DrawCharInCGRAM(uint8 u8LcdNumCpy,from1to8 tuDDRAM_LocationCpy,uint8 *pu8CharDrawing)
{
	tenuErrorStatus errorstatus;
	uint8 localcounter;
	tuDDRAM_LocationCpy--;
	if(u8LcdNumCpy>=MaxLcdNum||tuDDRAM_LocationCpy>7)
		errorstatus=P_OUT_OF_RANGE;
	else
	{
		if(AC_Place==PANEL)
		{
			LCD_get_PanelCurentPosition(u8LcdNumCpy,&CurrentPosition);
		    AC_Place=CGRAM;
		}
		LCD_enuSendCmd(u8LcdNumCpy ,0x40+8*tuDDRAM_LocationCpy);
		for(localcounter=0;localcounter<8;localcounter++)
			LCD_enuWriteChar(u8LcdNumCpy ,pu8CharDrawing[localcounter]);	
	}
	return errorstatus;
}

tenuErrorStatus LCD_Draw_n_Chars_InCGRAM(uint8 u8LcdNumCpy,from1to8 tuNumOfCharsCpy,from1to8 tuStartDDRAM_LocationCpy,uint8 p2u8CharDrawing[][8])
{
	tenuErrorStatus errorstatus;
	uint8 localcounter=0,localcounter2=0;
	tuStartDDRAM_LocationCpy--;
	if(u8LcdNumCpy>=MaxLcdNum||tuStartDDRAM_LocationCpy>7||(tuStartDDRAM_LocationCpy+tuNumOfCharsCpy>8)||tuNumOfCharsCpy==0)
		errorstatus=P_OUT_OF_RANGE;
	else
	{
		if(AC_Place==PANEL)
		{
			LCD_get_PanelCurentPosition(u8LcdNumCpy,&CurrentPosition);
		    AC_Place=CGRAM;
		}
		LCD_enuSendCmd(u8LcdNumCpy ,0x40+8*tuStartDDRAM_LocationCpy);
		for(;localcounter2<8||(localcounter2=0,localcounter++,localcounter<tuNumOfCharsCpy);localcounter2++)
		{
			LCD_enuWriteChar(u8LcdNumCpy ,p2u8CharDrawing[localcounter][localcounter2]);
		}	
	}
	return errorstatus;
}

tenuErrorStatus LCD_W_Char_FromCGRAM_WithShftData_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, from1to8 enuDDRAM_addressNum)
{
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	enuDDRAM_addressNum--;
	from1to8 cpyarray[2]={0};
	cpyarray[0]=enuDDRAM_addressNum;
	if(enuDDRAM_addressNum<8)
	{
		enuDDRAM_addressNum+=8;
		errorstatus=LCD_writeWithShftCurentPosData_InYX(u8LcdNumCpy,u8LcdLineNumCpy,u8LcdClmnNumCpy,cpyarray); 
	}
	return errorstatus;
}
tenuErrorStatus LCD_W_Char_FromCGRAM_IN_Cur_PosWithShftData(uint8 u8LcdNumCpy ,from1to8 enuDDRAM_addressNum)
{
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	from1to8 cpyarray[2]={0};
	cpyarray[0]=enuDDRAM_addressNum;
	enuDDRAM_addressNum--;
	if(enuDDRAM_addressNum<8)
	{
		enuDDRAM_addressNum+=8;
		errorstatus=LCD_write_IN_Cur_PosWithShftCurentPosData(u8LcdNumCpy ,cpyarray);
	}
	return errorstatus;
}
tenuErrorStatus LCD_enuWriteCharFromCGRAM_IN_Cur_Pos(uint8 u8LcdNumCpy ,from1to8 enuDDRAM_addressNum)
{
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	from1to8 cpyarray[2]={0};
	cpyarray[0]=enuDDRAM_addressNum;
	enuDDRAM_addressNum--;
	if(enuDDRAM_addressNum<8)
	{
		enuDDRAM_addressNum+=8;
		errorstatus=LCD_enuWriteData_IN_Cur_Pos(u8LcdNumCpy ,cpyarray);
	}
	return errorstatus;	
}
tenuErrorStatus LCD_enuWriteWriteCharFromCGRAM_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, from1to8 enuDDRAM_addressNum)
{
	tenuErrorStatus errorstatus=P_OUT_OF_RANGE;
	from1to8 cpyarray[2]={0};
	cpyarray[0]=enuDDRAM_addressNum;
	enuDDRAM_addressNum--;
	if(enuDDRAM_addressNum<8)
	{
		enuDDRAM_addressNum+=8;
		errorstatus=LCD_enuWriteData_InYX(u8LcdNumCpy ,u8LcdLineNumCpy,u8LcdClmnNumCpy,cpyarray);
	}
	return errorstatus;	
}

/******************************************************************************/
