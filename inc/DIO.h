/*****************************************/
/** Desc   : DIO header file             */
/** Author : Yousef Ahmed Shama          */
/** Date   : 9 Sep 2023                  */
/** Version: 1.2V           			 */
/*****************************************/
#ifndef DIO_h
#define DIO_h
#include "DIO_STD_Types.h"
/*****************************************/
extern group_of_8bins group1,group2,group3,group4;
/*****************************************/
void DIO_vidInit(void);
tenuErrorStatus DIO_enuSetPinDir(uint8 u8PinNumCpy,INPUT_OUTPUT enuPinDirCpy);
tenuErrorStatus DIO_enuSetPinValue(uint8 u8PinNumCpy ,High_Low enuPinValueCpy);
tenuErrorStatus DIO_enuReadPinValue(uint8 u8PinNumCpy ,High_Low * enuPtrPinValue);
tenuErrorStatus DIO_enuSetPinPullUp(uint8 u8PinNumCpy ,active_disable enuPin_PullUpCpy);
/************************************************************************************************/
/**********************************************/
tenuErrorStatus DIO_enuSet_PortDir(A_B_C_D enuPortName ,uint8 u8PortDirCpy);
tenuErrorStatus DIO_enuSet_Port_binDir(A_B_C_D enuPortName ,uint8 u8PortPinNum,INPUT_OUTPUT enuPinDirCpy);
/**********************************************/
tenuErrorStatus DIO_enuSet_PortValue(A_B_C_D enuPortName ,uint8 u8PortvalueCpy);
tenuErrorStatus DIO_enuSet_Port_binValue(A_B_C_D enuPortName ,uint8 u8PortPinNum,High_Low enuPinValueCpy);
/**********************************************/
tenuErrorStatus DIO_enuRead_PortValue(A_B_C_D enuPortName ,uint8 * u8PtrPortValue);
tenuErrorStatus DIO_enuRead_Port_binValue(A_B_C_D enuPortName ,uint8 u8PortPinNum,High_Low * enuPtrPort_binValue);
/**********************************************/
tenuErrorStatus DIO_enuSet_PullUpPort(A_B_C_D enuPortName ,uint8 u8Port_PullUpCpy);
tenuErrorStatus DIO_enuSet_PullUpPort_bin(A_B_C_D enuPortName ,uint8 u8PortPinNum,active_disable enuPin_PullUpCpy);
/**********************************************/
tenuErrorStatus DIO_enuSetArray_of_binsDirBits   (uint8 *array_of_bins,uint8 ArraySizeCpy,uint32  u32BinsDirBitsCpy);
tenuErrorStatus DIO_enuSetArray_of_binsValueBits (uint8 *array_of_bins,uint8 ArraySizeCpy,uint32  u32Bins_bitsCpy  );
tenuErrorStatus DIO_enuReadArray_of_binsValueBits(uint8 *array_of_bins,uint8 ArraySizeCpy,uint32 *u32PtrBins_bits  );
tenuErrorStatus DIO_enuSetArray_of_binsPullUpBits(uint8 *array_of_bins,uint8 ArraySizeCpy,uint32  u32Bins_bitsCpy  );
/**********************************************/
tenuErrorStatus DIO_enuSetPinGroupDirBits   (group_of_8bins Group,range1_8 enuGroupSizeCpy,uint8  u8GroupDirBitsCpy);
tenuErrorStatus DIO_enuSetPinGroupValueBits (group_of_8bins Group,range1_8 enuGroupSizeCpy,uint8  u8Group_bitsCpy  );
tenuErrorStatus DIO_enuReadPinGroupValueBits(group_of_8bins Group,range1_8 enuGroupSizeCpy,uint8 *u8PtrGroup_bits  );
tenuErrorStatus DIO_enuSetPinGroupPullUpBits(group_of_8bins Group,range1_8 enuGroupSizeCpy,uint8  u8Group_bitsCpy  );
/************************************************************************************************/
#endif

