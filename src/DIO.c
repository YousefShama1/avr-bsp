/*****************************************/
/** Desc   : DIO code file               */
/** Author : Yousef Ahmed Shama          */
/** Date   : 9 Sep 2023                  */
/** Version: 1.2V           			 */
/*****************************************/
#include "STD_Types.h"
#include "BIT_Math.h"
#include "DIO.h"
#include "DIO_cfg.h"
#include "DIO_priv.h"
void DIO_vidInit(void)
{
	DDRA=conc(DIO_PIN_DIR_0,DIO_PIN_DIR_1,DIO_PIN_DIR_2,DIO_PIN_DIR_3,DIO_PIN_DIR_4,DIO_PIN_DIR_5,DIO_PIN_DIR_6,DIO_PIN_DIR_7);
	ODRA=~DDRA;
	DDRB=conc(DIO_PIN_DIR_8,DIO_PIN_DIR_9,DIO_PIN_DIR_10,DIO_PIN_DIR_11,DIO_PIN_DIR_12,DIO_PIN_DIR_13,DIO_PIN_DIR_14,DIO_PIN_DIR_15);
	ODRB=~DDRB;
	DDRC=conc(DIO_PIN_DIR_16,DIO_PIN_DIR_17,DIO_PIN_DIR_18,DIO_PIN_DIR_19,DIO_PIN_DIR_20,DIO_PIN_DIR_21,DIO_PIN_DIR_22,DIO_PIN_DIR_23);
	ODRC=~DDRC;
	DDRD=conc(DIO_PIN_DIR_24,DIO_PIN_DIR_25,DIO_PIN_DIR_26,DIO_PIN_DIR_27,DIO_PIN_DIR_28,DIO_PIN_DIR_29,DIO_PIN_DIR_30,DIO_PIN_DIR_31);
	ODRD=~DDRD;
}

tenuErrorStatus DIO_enuSetPinDir(uint8 u8PinNumCpy,INPUT_OUTPUT enuPinDirCpy)
{
	tenuErrorStatus error_status;
	if(enuPinDirCpy>1||u8PinNumCpy>31)
		error_status=P_OUT_OF_RANGE;
	else
	{
		error_status=E_OK;
		if(u8PinNumCpy<8)
		{
			PUT_BIT(DDRA,u8PinNumCpy,enuPinDirCpy);
			#if Default_Resistor == PULL_UP
			    PUT_BIT(ODRA,u8PinNumCpy,!enuPinDirCpy);
			#elif Default_Resistor == NoPullUp
			    PUT_BIT(ODRA,u8PinNumCpy,0);
			#endif
		}
		else if(u8PinNumCpy<16)
		{
			PUT_BIT(DDRB,(u8PinNumCpy%8),enuPinDirCpy);
			#if Default_Resistor == PULL_UP
			    PUT_BIT(ODRB,(u8PinNumCpy%8),!enuPinDirCpy);
			#elif Default_Resistor == NoPullUp
			    PUT_BIT(ODRB,(u8PinNumCpy%8),0);
			#endif
		}
		else if(u8PinNumCpy<24)
		{
			PUT_BIT(DDRC,(u8PinNumCpy%8),enuPinDirCpy);
			#if Default_Resistor == PULL_UP
			    PUT_BIT(ODRC,(u8PinNumCpy%8),!enuPinDirCpy);
			#elif Default_Resistor == NoPullUp
			    PUT_BIT(ODRC,(u8PinNumCpy%8),0);
			#endif
		}
		else
		{
			PUT_BIT(DDRD,(u8PinNumCpy%8),enuPinDirCpy);
			#if Default_Resistor == PULL_UP
			    PUT_BIT(ODRD,(u8PinNumCpy%8),!enuPinDirCpy);
			#elif Default_Resistor == NoPullUp
			    PUT_BIT(ODRD,(u8PinNumCpy%8),0);
			#endif
		}
	}
	return error_status;
}

tenuErrorStatus DIO_enuSetPinValue(uint8 u8PinNumCpy ,High_Low enuPinValueCpy)
{
	tenuErrorStatus error_status;
	if(enuPinValueCpy>1||u8PinNumCpy>31)
		error_status=P_OUT_OF_RANGE;
	else
	{
		error_status=E_OK;
		if(u8PinNumCpy<8)
			PUT_BIT(ODRA,u8PinNumCpy,enuPinValueCpy);
		else if(u8PinNumCpy<16)
			PUT_BIT(ODRB,(u8PinNumCpy%8),enuPinValueCpy);
		else if(u8PinNumCpy<24)
			PUT_BIT(ODRC,(u8PinNumCpy%8),enuPinValueCpy);
		else
			PUT_BIT(ODRD,(u8PinNumCpy%8),enuPinValueCpy);
	}
	return error_status;
}

tenuErrorStatus DIO_enuReadPinValue(uint8 u8PinNumCpy ,High_Low * enuPtrPinValue)
{
	tenuErrorStatus error_status;
	if(u8PinNumCpy>31)
		error_status=P_OUT_OF_RANGE;
	else if(enuPtrPinValue==NULL)
		error_status=P_IS_NULL;
	else
	{
		error_status=E_OK;
		if(u8PinNumCpy<8)
			* enuPtrPinValue=GET_BIT(IDRA,u8PinNumCpy);
		else if(u8PinNumCpy<16)
			* enuPtrPinValue=GET_BIT(IDRB,(u8PinNumCpy%8));
		else if(u8PinNumCpy<24)
			* enuPtrPinValue=GET_BIT(IDRC,(u8PinNumCpy%8));
		else
			* enuPtrPinValue=GET_BIT(IDRD,(u8PinNumCpy%8));
	}
	return error_status;
}

tenuErrorStatus DIO_enuSetPinPullUp(uint8 u8PinNumCpy ,active_disable enuPin_PullUpCpy)
{
	return DIO_enuSetPinValue(u8PinNumCpy ,enuPin_PullUpCpy);
}
/*****************************************************************************************/
tenuErrorStatus DIO_enuSet_PortDir(A_B_C_D enuPortName ,uint8 u8PortDirCpy)
{
	tenuErrorStatus error_status=E_OK;
	if(enuPortName=='a'||enuPortName=='A'||enuPortName==1||enuPortName==1)
	{
		DDRA=u8PortDirCpy;
		#if Default_Resistor == PULL_UP
		    ODRA=~DDRA;
		#elif Default_Resistor == NoPullUp
		    ODRA=0;
		#endif
	}
	else if(enuPortName=='b'||enuPortName=='B'||enuPortName==2||enuPortName==2)
	{
		DDRB=u8PortDirCpy;
		#if Default_Resistor == PULL_UP
		    ODRB=~DDRB;
		#elif Default_Resistor == NoPullUp
		    ODRB=0;
		#endif
	}
	else if(enuPortName=='c'||enuPortName=='C'||enuPortName==3||enuPortName==3)
	{
		DDRC=u8PortDirCpy;
		#if Default_Resistor == PULL_UP
		    ODRC=~DDRC;
		#elif Default_Resistor == NoPullUp
		    ODRC=0;
		#endif
	}
	else if(enuPortName=='d'||enuPortName=='D'||enuPortName==4||enuPortName==4)
	{
		DDRD=u8PortDirCpy;
		#if Default_Resistor == PULL_UP
		    ODRD=~DDRD;
		#elif Default_Resistor == NoPullUp
		    ODRD=0;
		#endif
	}
	else
		error_status=E_NOK;
	return error_status;
}

tenuErrorStatus DIO_enuSet_Port_binDir(A_B_C_D enuPortName ,uint8 u8PortPinNum,INPUT_OUTPUT enuPinDirCpy)
{
	tenuErrorStatus error_status=E_OK;
	if(enuPinDirCpy>1||u8PortPinNum>7)
		error_status=P_OUT_OF_RANGE;
	else
	{
		if(enuPortName=='a'||enuPortName=='A'||enuPortName==1)
		{
			PUT_BIT(DDRA,u8PortPinNum,enuPinDirCpy);
			#if Default_Resistor == PULL_UP
			    PUT_BIT(ODRA,u8PortPinNum,!enuPinDirCpy);
			#elif Default_Resistor == NoPullUp
			    PUT_BIT(ODRA,u8PortPinNum,0);
			#endif
		}
		else if(enuPortName=='b'||enuPortName=='B'||enuPortName==2)
		{
			PUT_BIT(DDRB,u8PortPinNum,enuPinDirCpy);
			#if Default_Resistor == PULL_UP
			    PUT_BIT(ODRB,u8PortPinNum,!enuPinDirCpy);
			#elif Default_Resistor == NoPullUp
			    PUT_BIT(ODRB,u8PortPinNum,0);
			#endif
		}
		else if(enuPortName=='c'||enuPortName=='C'||enuPortName==3)
		{
			PUT_BIT(DDRC,u8PortPinNum,enuPinDirCpy);
			#if Default_Resistor == PULL_UP
			    PUT_BIT(ODRC,u8PortPinNum,!enuPinDirCpy);
			#elif Default_Resistor == NoPullUp
			    PUT_BIT(ODRC,u8PortPinNum,0);
			#endif
		}
		else if(enuPortName=='d'||enuPortName=='D'||enuPortName==4)
		{
			PUT_BIT(DDRD,u8PortPinNum,enuPinDirCpy);
			#if Default_Resistor == PULL_UP
			    PUT_BIT(ODRD,u8PortPinNum,!enuPinDirCpy);
		    #elif Default_Resistor == NoPullUp
			    PUT_BIT(ODRD,u8PortPinNum,0);
			#endif
		}
		else
			error_status=E_NOK;
	}
	return error_status;
}

tenuErrorStatus DIO_enuSet_PortValue(A_B_C_D enuPortName ,uint8 u8PortvalueCpy)
{
	tenuErrorStatus error_status=E_OK;
	if(enuPortName=='a'||enuPortName=='A'||enuPortName==1)
		ODRA=u8PortvalueCpy;
	else if(enuPortName=='b'||enuPortName=='B'||enuPortName==2)
		ODRB=u8PortvalueCpy;
	else if(enuPortName=='c'||enuPortName=='C'||enuPortName==3)
		ODRC=u8PortvalueCpy;
	else if(enuPortName=='d'||enuPortName=='D'||enuPortName==4)
		ODRD=u8PortvalueCpy;
	else
		error_status=E_NOK;
	return error_status;
}

tenuErrorStatus DIO_enuSet_Port_binValue(A_B_C_D enuPortName ,uint8 u8PortPinNum,High_Low enuPinValueCpy)
{
	tenuErrorStatus error_status=E_OK;
	if(enuPinValueCpy>1||u8PortPinNum>7)
		error_status=P_OUT_OF_RANGE;
	else
	{
		if(enuPortName=='a'||enuPortName=='A'||enuPortName==1)
			PUT_BIT(ODRA,u8PortPinNum,enuPinValueCpy);
		else if(enuPortName=='b'||enuPortName=='B'||enuPortName==2)
			PUT_BIT(ODRB,u8PortPinNum,enuPinValueCpy);
		else if(enuPortName=='c'||enuPortName=='C'||enuPortName==3)
			PUT_BIT(ODRC,u8PortPinNum,enuPinValueCpy);
		else if(enuPortName=='d'||enuPortName=='D'||enuPortName==4)
			PUT_BIT(ODRD,u8PortPinNum,enuPinValueCpy);
		else
			error_status=E_NOK;
	}
	return error_status;
}

tenuErrorStatus DIO_enuRead_PortValue(A_B_C_D enuPortName ,uint8 * u8PtrPortValue)
{
	tenuErrorStatus error_status=E_OK;
	if(u8PtrPortValue==NULL)
		error_status=P_IS_NULL;
	else
	{
		if(enuPortName=='a'||enuPortName=='A'||enuPortName==1)
			* u8PtrPortValue=IDRA;
		else if(enuPortName=='b'||enuPortName=='B'||enuPortName==2)
			* u8PtrPortValue=IDRB;
		else if(enuPortName=='c'||enuPortName=='C'||enuPortName==3)
			* u8PtrPortValue=IDRC;
		else if(enuPortName=='d'||enuPortName=='D'||enuPortName==4)
			* u8PtrPortValue=IDRD;
		else
			error_status=E_NOK;
	}
	return error_status;
}

tenuErrorStatus DIO_enuRead_Port_binValue(A_B_C_D enuPortName ,uint8 u8PortPinNum,High_Low * enuPtrPort_binValue)
{
	tenuErrorStatus error_status=E_OK;
	if(enuPtrPort_binValue==NULL)
		error_status=P_IS_NULL;
	else
	{
		if(enuPortName=='a'||enuPortName=='A'||enuPortName==1)
			* enuPtrPort_binValue=GET_BIT(IDRA,u8PortPinNum);
		else if(enuPortName=='b'||enuPortName=='B'||enuPortName==2)
			* enuPtrPort_binValue=GET_BIT(IDRB,u8PortPinNum);
		else if(enuPortName=='c'||enuPortName=='C'||enuPortName==3)
			* enuPtrPort_binValue=GET_BIT(IDRC,u8PortPinNum);
		else if(enuPortName=='d'||enuPortName=='D'||enuPortName==4)
			* enuPtrPort_binValue=GET_BIT(IDRD,u8PortPinNum);
		else
			error_status=E_NOK;
	}
	return error_status;
}

tenuErrorStatus DIO_enuSet_PullUpPort(A_B_C_D enuPortName ,uint8 u8Port_PullUpCpy)
{
	return DIO_enuSet_PortValue(enuPortName , u8Port_PullUpCpy);
}

tenuErrorStatus DIO_enuSet_PullUpPort_bin(A_B_C_D enuPortName ,uint8 u8PortPinNum,active_disable enuPin_PullUpCpy)
{
	return DIO_enuSet_Port_binValue(enuPortName ,u8PortPinNum,enuPin_PullUpCpy);
}
/*********************************************************************************************************************/
tenuErrorStatus DIO_enuSetArray_of_binsDirBits   (uint8 *array_of_bins,uint8 ArraySizeCpy,uint32  u32BinsDirBitsCpy)
{
	uint8 local_counter;
	tenuErrorStatus error_status=E_OK;
	if(ArraySizeCpy>32)
		error_status=P_OUT_OF_RANGE;
	else
	{
		for(local_counter=0;local_counter<ArraySizeCpy;local_counter++)
		{
			if(DIO_enuSetPinDir(array_of_bins[local_counter],GET_BIT(u32BinsDirBitsCpy,local_counter)))
			{
				error_status=P_OUT_OF_RANGE;
			}
		}
	}
	return error_status;
}

tenuErrorStatus DIO_enuSetArray_of_binsValueBits (uint8 *array_of_bins,uint8 ArraySizeCpy,uint32  u32Bins_bitsCpy  )
{
	uint8 local_counter;
	tenuErrorStatus error_status=E_OK;
	if(ArraySizeCpy>32)
		error_status=P_OUT_OF_RANGE;
	else
	{
		for(local_counter=0;local_counter<ArraySizeCpy;local_counter++)
		{
			if(DIO_enuSetPinValue(array_of_bins[local_counter],GET_BIT(u32Bins_bitsCpy,local_counter)))
			{
				error_status=P_OUT_OF_RANGE;
			}
		}
	}
	return error_status;
}

tenuErrorStatus DIO_enuReadArray_of_binsValueBits(uint8 *array_of_bins,uint8 ArraySizeCpy,uint32 *u32PtrBins_bits  )
{
	uint8 local_counter;
	High_Low state;
	*u32PtrBins_bits=0;
	tenuErrorStatus error_status=E_OK;
	if(u32PtrBins_bits==NULL)
		error_status=P_IS_NULL;
	else if(ArraySizeCpy>32)
		error_status=P_OUT_OF_RANGE;
	else
	{
		for(local_counter=0;local_counter<ArraySizeCpy;local_counter++)
		{
			if(array_of_bins[local_counter]>31)
			{
				error_status=P_OUT_OF_RANGE;
				continue;
			}
			DIO_enuReadPinValue(array_of_bins[local_counter] ,&state);
			PUT_BIT(*u32PtrBins_bits,local_counter,state);
		}
	}
	return error_status;
}

tenuErrorStatus DIO_enuSetArray_of_binsPullUpBits(uint8 *array_of_bins,uint8 ArraySizeCpy,uint32  u32Bins_bitsCpy  )
{
	return DIO_enuSetArray_of_binsValueBits(array_of_bins,ArraySizeCpy,u32Bins_bitsCpy );
}
/********************************************************************************************************************/
tenuErrorStatus DIO_enuSetPinGroupDirBits   (group_of_8bins Group,range1_8 enuGroupSizeCpy,uint8  u8GroupDirBitsCpy)
{
	return DIO_enuSetArray_of_binsDirBits   (Group,enuGroupSizeCpy,u8GroupDirBitsCpy);
}
tenuErrorStatus DIO_enuSetPinGroupValueBits (group_of_8bins Group,range1_8 enuGroupSizeCpy,uint8  u8Group_bitsCpy  )
{
	return DIO_enuSetArray_of_binsValueBits (Group,enuGroupSizeCpy,u8Group_bitsCpy);
}
tenuErrorStatus DIO_enuReadPinGroupValueBits(group_of_8bins Group,range1_8 enuGroupSizeCpy,uint8 *u8PtrGroup_bits  )
{
	return DIO_enuReadArray_of_binsValueBits(Group,enuGroupSizeCpy,(uint32 *)u8PtrGroup_bits);
}
tenuErrorStatus DIO_enuSetPinGroupPullUpBits(group_of_8bins Group,range1_8 enuGroupSizeCpy,uint8  u8Group_bitsCpy  )
{
	return DIO_enuSetArray_of_binsValueBits (Group,enuGroupSizeCpy,u8Group_bitsCpy);
}

/**********************************************************************************************************************/

