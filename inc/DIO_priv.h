/*********************************************/
/** Desc   : DIO private header file         */
/** Author : Yousef Ahmed Shama              */
/** Date   : 9 Sep 2023                      */
/** Version: 1.2V               			 */
/*********************************************/
#ifndef DIO_priv_h
#define DIO_priv_h
/************************************************************************************************/
/*******************************************/
#define INPUT  0                          
#define OUTPUT 1
/*******************************************/
#define  PULL_UP             1
#define  NoPullUp            0
/*******************************************/
#define ODRA     *((uint8*)0x3B)
#define DDRA     *((uint8*)0x3A)
#define IDRA     *((vuint8)0x39)
#define ODRB     *((uint8*)0x38) 
#define DDRB     *((uint8*)0x37) 
#define IDRB     *((vuint8)0x36) 
#define ODRC     *((uint8*)0x35)
#define DDRC     *((uint8*)0x34)
#define IDRC     *((vuint8)0x33)
#define ODRD     *((uint8*)0x32)
#define DDRD     *((uint8*)0x31)
#define IDRD     *((vuint8)0x30)
/*******************************************/
/*******************************************************************************/
#define conc(b0,b1,b2,b3,b4,b5,b6,b7)         conc_h(b0,b1,b2,b3,b4,b5,b6,b7)
#define conc_h(b0,b1,b2,b3,b4,b5,b6,b7)       0b##b7##b6##b5##b4##b3##b2##b1##b0
/*******************************************************************************/
/*****************************************/
#ifndef DIO_PIN_DIR_0     
#define DIO_PIN_DIR_0     INPUT
#endif                    
#ifndef DIO_PIN_DIR_1     
#define DIO_PIN_DIR_1     INPUT
#endif                    
#ifndef DIO_PIN_DIR_2     
#define DIO_PIN_DIR_2     INPUT
#endif                    
#ifndef DIO_PIN_DIR_3     
#define DIO_PIN_DIR_3     INPUT
#endif                    
#ifndef DIO_PIN_DIR_4     
#define DIO_PIN_DIR_4     INPUT
#endif                    
#ifndef DIO_PIN_DIR_5     
#define DIO_PIN_DIR_5     INPUT
#endif                    
#ifndef DIO_PIN_DIR_6     
#define DIO_PIN_DIR_6     INPUT
#endif                    
#ifndef DIO_PIN_DIR_7     
#define DIO_PIN_DIR_7     INPUT
#endif                    
#ifndef DIO_PIN_DIR_8     
#define DIO_PIN_DIR_8     INPUT
#endif                    
#ifndef DIO_PIN_DIR_9     
#define DIO_PIN_DIR_9     INPUT
#endif
#ifndef DIO_PIN_DIR_10    
#define DIO_PIN_DIR_10    INPUT
#endif                    
#ifndef DIO_PIN_DIR_11    
#define DIO_PIN_DIR_11    INPUT
#endif                    
#ifndef DIO_PIN_DIR_12    
#define DIO_PIN_DIR_12    INPUT
#endif                    
#ifndef DIO_PIN_DIR_13    
#define DIO_PIN_DIR_13    INPUT
#endif                    
#ifndef DIO_PIN_DIR_14    
#define DIO_PIN_DIR_14    INPUT
#endif                    
#ifndef DIO_PIN_DIR_15    
#define DIO_PIN_DIR_15    INPUT
#endif                    
#ifndef DIO_PIN_DIR_16    
#define DIO_PIN_DIR_16    INPUT
#endif                    
#ifndef DIO_PIN_DIR_17    
#define DIO_PIN_DIR_17    INPUT
#endif                    
#ifndef DIO_PIN_DIR_18    
#define DIO_PIN_DIR_18    INPUT
#endif                    
#ifndef DIO_PIN_DIR_19    
#define DIO_PIN_DIR_19    INPUT
#endif                    
#ifndef DIO_PIN_DIR_20    
#define DIO_PIN_DIR_20    INPUT
#endif                    
#ifndef DIO_PIN_DIR_21    
#define DIO_PIN_DIR_21    INPUT
#endif                    
#ifndef DIO_PIN_DIR_22    
#define DIO_PIN_DIR_22    INPUT
#endif                    
#ifndef DIO_PIN_DIR_23    
#define DIO_PIN_DIR_23    INPUT
#endif                    
#ifndef DIO_PIN_DIR_24    
#define DIO_PIN_DIR_24    INPUT
#endif                    
#ifndef DIO_PIN_DIR_25    
#define DIO_PIN_DIR_25    INPUT
#endif                    
#ifndef DIO_PIN_DIR_26    
#define DIO_PIN_DIR_26    INPUT
#endif                    
#ifndef DIO_PIN_DIR_27    
#define DIO_PIN_DIR_27    INPUT
#endif                    
#ifndef DIO_PIN_DIR_28    
#define DIO_PIN_DIR_28    INPUT
#endif                    
#ifndef DIO_PIN_DIR_29    
#define DIO_PIN_DIR_29    INPUT
#endif                    
#ifndef DIO_PIN_DIR_30    
#define DIO_PIN_DIR_30    INPUT
#endif                    
#ifndef DIO_PIN_DIR_31    
#define DIO_PIN_DIR_31    INPUT
#endif                    
/*****************************************/
/************************************************************************************************/
#endif 
/*****************************************End Of File********************************************/