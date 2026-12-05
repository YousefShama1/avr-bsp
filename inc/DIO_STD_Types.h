/*********************************************/
/** Desc   : DIO Standard types              */
/** Author : Yousef Ahmed Shama              */
/** Date   : 21 Sep 2023                      */
/** Version: 1.3V               			 */
/*********************************************/
#ifndef DIO_STD_Types_h
#define DIO_STD_Types_h
#include "STD_Types.h"
typedef enum
{
	A=1,B=2,C=3,D=4,
	Port_A='A',Port_B='B',Port_C='C',Port_D='D',
	port_a='a',port_b='b',port_c='c',port_d='d'
}A_B_C_D;
typedef enum
{
	Low=0,High=1
}High_Low;
typedef enum
{
	disable=0,active=1
}active_disable;
typedef enum
{
	INPUT=0,OUTPUT=1
}INPUT_OUTPUT;
typedef unsigned char range1_8;
typedef unsigned char group_of_8bins[8];
typedef struct
{
	uint8 b0:1;
	uint8 b1:1;
	uint8 b2:1;
	uint8 b3:1;
	uint8 b4:1;
	uint8 b5:1;
	uint8 b6:1;
	uint8 b7:1;
}bits;
/*************************************************PORTA*************************************************/
#define PORTA       *((uint8*)0x3B)
#define PORTA0     (*((bits*)0x3B)).b0
#define PORTA1     (*((bits*)0x3B)).b1
#define PORTA2     (*((bits*)0x3B)).b2
#define PORTA3     (*((bits*)0x3B)).b3
#define PORTA4     (*((bits*)0x3B)).b4
#define PORTA5     (*((bits*)0x3B)).b5
#define PORTA6     (*((bits*)0x3B)).b6
#define PORTA7     (*((bits*)0x3B)).b7
/*************************************************PORTB*************************************************/
#define PORTB       *((uint8*)0x38)
#define PORTB0     (*((bits*)0x38)).b0
#define PORTB1     (*((bits*)0x38)).b1
#define PORTB2     (*((bits*)0x38)).b2
#define PORTB3     (*((bits*)0x38)).b3
#define PORTB4     (*((bits*)0x38)).b4
#define PORTB5     (*((bits*)0x38)).b5
#define PORTB6     (*((bits*)0x38)).b6
#define PORTB7     (*((bits*)0x38)).b7
/*************************************************PORTC*************************************************/
#define PORTC       *((uint8*)0x35)
#define PORTC0     (*((bits*)0x35)).b0
#define PORTC1     (*((bits*)0x35)).b1
#define PORTC2     (*((bits*)0x35)).b2
#define PORTC3     (*((bits*)0x35)).b3
#define PORTC4     (*((bits*)0x35)).b4
#define PORTC5     (*((bits*)0x35)).b5
#define PORTC6     (*((bits*)0x35)).b6
#define PORTC7     (*((bits*)0x35)).b7
/*************************************************PORTD*************************************************/
#define PORTD       *((uint8*)0x32)
#define PORTD0     (*((bits*)0x32)).b0
#define PORTD1     (*((bits*)0x32)).b1
#define PORTD2     (*((bits*)0x32)).b2
#define PORTD3     (*((bits*)0x32)).b3
#define PORTD4     (*((bits*)0x32)).b4
#define PORTD5     (*((bits*)0x32)).b5
#define PORTD6     (*((bits*)0x32)).b6
#define PORTD7     (*((bits*)0x32)).b7
/*************************************************TRISA*************************************************/
#define TRISA        *((uint8*)0x3A)
#define TRISA0      (*((bits*)0x3A)).b0
#define TRISA1      (*((bits*)0x3A)).b1
#define TRISA2      (*((bits*)0x3A)).b2
#define TRISA3      (*((bits*)0x3A)).b3
#define TRISA4      (*((bits*)0x3A)).b4
#define TRISA5      (*((bits*)0x3A)).b5
#define TRISA6      (*((bits*)0x3A)).b6
#define TRISA7      (*((bits*)0x3A)).b7
/*************************************************TRISB*************************************************/
#define TRISB        *((uint8*)0x37)
#define TRISB0      (*((bits*)0x37)).b0
#define TRISB1      (*((bits*)0x37)).b1
#define TRISB2      (*((bits*)0x37)).b2
#define TRISB3      (*((bits*)0x37)).b3
#define TRISB4      (*((bits*)0x37)).b4
#define TRISB5      (*((bits*)0x37)).b5
#define TRISB6      (*((bits*)0x37)).b6
#define TRISB7      (*((bits*)0x37)).b7
/*************************************************TRISC*************************************************/
#define TRISC        *((uint8*)0x34)
#define TRISC0      (*((bits*)0x34)).b0
#define TRISC1      (*((bits*)0x34)).b1
#define TRISC2      (*((bits*)0x34)).b2
#define TRISC3      (*((bits*)0x34)).b3
#define TRISC4      (*((bits*)0x34)).b4
#define TRISC5      (*((bits*)0x34)).b5
#define TRISC6      (*((bits*)0x34)).b6
#define TRISC7      (*((bits*)0x34)).b7
/*************************************************TRISD*************************************************/
#define TRISD        *((uint8*)0x31)
#define TRISD0      (*((bits*)0x31)).b0
#define TRISD1      (*((bits*)0x31)).b1
#define TRISD2      (*((bits*)0x31)).b2
#define TRISD3      (*((bits*)0x31)).b3
#define TRISD4      (*((bits*)0x31)).b4
#define TRISD5      (*((bits*)0x31)).b5
#define TRISD6      (*((bits*)0x31)).b6
#define TRISD7      (*((bits*)0x31)).b7
/*************************************************PINA**************************************************/
#define PINA0       GET_BIT(*((vuint8)0x39),0)
#define PINA1       GET_BIT(*((vuint8)0x39),1)
#define PINA2       GET_BIT(*((vuint8)0x39),2)
#define PINA3       GET_BIT(*((vuint8)0x39),3)
#define PINA4       GET_BIT(*((vuint8)0x39),4)
#define PINA5       GET_BIT(*((vuint8)0x39),5)
#define PINA6       GET_BIT(*((vuint8)0x39),6)
#define PINA7       GET_BIT(*((vuint8)0x39),7)
#define PINA        PINA0|(PINA1<<1)|(PINA2<<2)|(PINA3<<3)|(PINA4<<4)|(PINA5<<5)|(PINA6<<6)|(PINA7<<7)
/*************************************************PINB**************************************************/
#define PINB0       GET_BIT(*((vuint8)0x36),0)
#define PINB1       GET_BIT(*((vuint8)0x36),1)
#define PINB2       GET_BIT(*((vuint8)0x36),2)
#define PINB3       GET_BIT(*((vuint8)0x36),3)
#define PINB4       GET_BIT(*((vuint8)0x36),4)
#define PINB5       GET_BIT(*((vuint8)0x36),5)
#define PINB6       GET_BIT(*((vuint8)0x36),6)
#define PINB7       GET_BIT(*((vuint8)0x36),7)
#define PINB        PINB0|(PINB1<<1)|(PINB2<<2)|(PINB3<<3)|(PINB4<<4)|(PINB5<<5)|(PINB6<<6)|(PINB7<<7)
/*************************************************PINC**************************************************/
#define PINC0       GET_BIT(*((vuint8)0x33),0)
#define PINC1       GET_BIT(*((vuint8)0x33),1)
#define PINC2       GET_BIT(*((vuint8)0x33),2)
#define PINC3       GET_BIT(*((vuint8)0x33),3)
#define PINC4       GET_BIT(*((vuint8)0x33),4)
#define PINC5       GET_BIT(*((vuint8)0x33),5)
#define PINC6       GET_BIT(*((vuint8)0x33),6)
#define PINC7       GET_BIT(*((vuint8)0x33),7)
#define PINC        PINC0|(PINC1<<1)|(PINC2<<2)|(PINC3<<3)|(PINC4<<4)|(PINC5<<5)|(PINC6<<6)|(PINC7<<7)
/*************************************************PIND**************************************************/
#define PIND0       GET_BIT(*((vuint8)0x30),0)
#define PIND1       GET_BIT(*((vuint8)0x30),1)
#define PIND2       GET_BIT(*((vuint8)0x30),2)
#define PIND3       GET_BIT(*((vuint8)0x30),3)
#define PIND4       GET_BIT(*((vuint8)0x30),4)
#define PIND5       GET_BIT(*((vuint8)0x30),5)
#define PIND6       GET_BIT(*((vuint8)0x30),6)
#define PIND7       GET_BIT(*((vuint8)0x30),7)
#define PIND        PIND0|(PIND1<<1)|(PIND2<<2)|(PIND3<<3)|(PIND4<<4)|(PIND5<<5)|(PIND6<<6)|(PIND7<<7)
/*******************************************************************************************************/
#endif
