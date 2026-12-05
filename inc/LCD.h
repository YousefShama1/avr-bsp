/*********************************************/
/** Desc   : LCD Interface header file       */
/** Author : Yousef Ahmed Shama              */
/** Date   :10 OCT 2023                      */
/** Version: 1.1V                 			 */
/*********************************************/
#ifndef LCD_h
#define LCD_h
/******************************************************************************/
typedef enum{DEC,INC}INC_DEC;
typedef enum{OFF,ON}ON_OFF;
typedef enum{LEFT,RIGHT}RIGHT_LEFT;
typedef enum{SMALL,LARGE}LARGE_SMALL;
typedef enum{deactivate,activate}activate_deactivate;
typedef enum{Cursor,Display}Display_Cursor;
typedef unsigned char from1to8;
/***********************************basic***************************************************/
void LCD_vidInit_all(void);
tenuErrorStatus LCD_vidInit(uint8 LcdNumcpy);
tenuErrorStatus LCD_enuSendCmd  (uint8 u8LcdNumCpy , uint8 u8CmdCpy );
tenuErrorStatus LCD_enuWriteChar(uint8 u8LcdNumCpy , uint8 u8CharCpy);
/*******************************************************************************************/
tenuErrorStatus LCD_enuRead_address_counter(uint8 u8LcdNumCpy , uint8 *u8pAdress_counter);
/*              read address of cursor position and store it in  *u8pAdress_counter 
/                line 1 from 0 to 63 ,  line 2 from 63 to 127                      */
/*******************************************************************************************/
tenuErrorStatus LCD_enuRead_BusyFlag(uint8 u8LcdNumCpy , uint8 *u8Busyflag);
tenuErrorStatus LCD_enuWaitBusyFlag(uint8 u8LcdNumCpy );
/*******************************************************************************************/
tenuErrorStatus LCD_enuReadChar(uint8 u8LcdNumCpy , uint8 *u8ReadedChar);
/*         read char from current position in panel then increment cursor position         */
/***********************************control*************************************************/
tenuErrorStatus LCD_enable_ShiftDisplay (uint8 u8LcdNumCpy);
tenuErrorStatus LCD_disable_ShiftDisplay(uint8 u8LcdNumCpy);
tenuErrorStatus LCD_Display_ON_OFF (uint8 u8LcdNumCpy,ON_OFF enuDisplayCpy );
tenuErrorStatus LCD_Cursor_ON_OFF  (uint8 u8LcdNumCpy,ON_OFF enuCursorCpy  );
tenuErrorStatus LCD_Blinking_ON_OFF(uint8 u8LcdNumCpy,ON_OFF enuBlinkingCpy);
tenuErrorStatus LCD_SetFont   (uint8 u8LcdNumCpy,LARGE_SMALL enuFontSizeCpy);
tenuErrorStatus LCD_set_cursor_MoveDir(uint8 u8LcdNumCpy,INC_DEC enuModeCpy);
tenuErrorStatus LCD_activate_deactivate_line2(uint8 u8LcdNumCpy,activate_deactivate enuline2_activationCpy);
tenuErrorStatus LCD_Display_Cursor_Blinking_ON_OFF(uint8 u8LcdNumCpy,ON_OFF enuDisplayCpy,ON_OFF enuCursorCpy,ON_OFF enuBlinkingCpy);
/**************************************************************general*************************************************************************/
/**************************************************************general*************************************************************************/
tenuErrorStatus LCD_Clear(uint8 u8LcdNumCpy);
tenuErrorStatus LCD_ReturnHome(uint8 u8LcdNumCpy);
tenuErrorStatus LCD_enuGoTo_Line_Clmn(uint8 u8LcdNumCpy,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy);
tenuErrorStatus LCD_get_PanelCurentPosition(uint8 u8LcdNumCpy,uint8 *pu8PanelCurentPositionCpy);
tenuErrorStatus LCD_Cursor_shift (uint8 u8LcdNumCpy,uint8 u8NumOfShiftCpy,RIGHT_LEFT enuShiftDirCpy);
tenuErrorStatus LCD_Display_shift(uint8 u8LcdNumCpy,uint8 u8NumOfShiftCpy,RIGHT_LEFT enuShiftDirCpy);
tenuErrorStatus LCD_shift(uint8 u8LcdNumCpy,Display_Cursor enuShiftType,uint8 u8NumOfShiftCpy,RIGHT_LEFT enuShiftDirCpy);
/*******************************************************       Write       ********************************************************************/
tenuErrorStatus LCD_enuWriteData_IN_Cur_Pos(uint8 u8LcdNumCpy ,uint8 *pu8Char);
tenuErrorStatus LCD_enuWriteData_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, uint8 *pu8Char);
tenuErrorStatus LCD_write_IN_Cur_PosWithShftCurentPosData(uint8 u8LcdNumCpy ,uint8 *pu8Char);
tenuErrorStatus LCD_writeWithShftCurentPosData_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, uint8 *pu8Char);
/*******************************************************        Read       ********************************************************************/
tenuErrorStatus LCD_enuReadChar_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, uint8 *u8ReadedChar);
/*                        read char from panel in YX(line,clmn)                                    */
tenuErrorStatus LCD_enuReadData(uint8 u8LcdNumCpy,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnStartCpy,uint8 u8LcdClmnEndCpy,uint8 *u8ReadedData);
/*      read data in specific line  from clmn to another and store it in array passed by use       */
/**********************************************************************************************************************************************/
/*******************************************************       delete      ********************************************************************/
tenuErrorStatus LCD_deleteCurentPositionChars(uint8 u8LcdNumCpy,uint8 u8NumOfCharsToDeleteCpy);
tenuErrorStatus LCD_deleteChars_InYX(uint8 u8LcdNumCpy,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy,uint8 u8NumOfCharsToDeleteCpy);
/**************************************************************general*************************************************************************/
/***********************************************************Display shift**********************************************************************/
tenuErrorStatus LCD_ShiftDisplayedData_write(uint8 u8LcdNumCpy,uint8 u8NumOfTimesToDisplayCpy,uint8 u8TimeBetweenMovesIn_msCpy,uint8 *pu8DataToDisplay);
tenuErrorStatus LCD_alwaysShiftDisplayedData_write(uint8 u8LcdNumCpy,uint8 u8TimeBetweenMovesIn_msCpy,uint8 *pu8DataToDisplay);
/**********************************************************************************************************************************************/
/**************************************************************DRAW IN CGRAM***************************************************************************/
tenuErrorStatus LCD_DrawCharInCGRAM(uint8 u8LcdNumCpy,from1to8 tuDDRAM_LocationCpy,uint8 *pu8CharDrawing);
tenuErrorStatus LCD_DrawCharLine_InCGRAM(uint8 u8LcdNumCpy,from1to8 tuDDRAM_LocationCpy,from1to8 tuLineNumCpy,uint8 u8CharLineDrawingCpy);
tenuErrorStatus LCD_Draw_n_Chars_InCGRAM(uint8 u8LcdNumCpy,from1to8 tuNumOfCharsCpy,from1to8 tuStartDDRAM_LocationCpy,uint8 p2u8CharDrawing[][8]);
/**************************************************************Write from  CGRAM***********************************************************************/
tenuErrorStatus LCD_W_Char_FromCGRAM_WithShftData_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, from1to8 enuDDRAM_addressNum);
tenuErrorStatus LCD_W_Char_FromCGRAM_IN_Cur_PosWithShftData(uint8 u8LcdNumCpy ,from1to8 enuDDRAM_addressNum);
tenuErrorStatus LCD_enuWriteCharFromCGRAM_IN_Cur_Pos(uint8 u8LcdNumCpy ,from1to8 enuDDRAM_addressNum);
tenuErrorStatus LCD_enuWriteWriteCharFromCGRAM_InYX(uint8 u8LcdNumCpy ,uint8 u8LcdLineNumCpy,uint8 u8LcdClmnNumCpy, from1to8 enuDDRAM_addressNum);
/******************************************************************************************************************************************************/
#endif