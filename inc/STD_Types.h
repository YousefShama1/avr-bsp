/*****************************************/
/** Desc   : Stdandard types header file */
/** Author : Yousef Ahmed Shama          */
/** Date   : 8 Sep 2023                  */
/** Version: 1.2V           			 */
/*****************************************/

#ifndef STD_TYPES_H
#define STD_TYPES_H
/*****************************************/
#define NULL ((void *)0)
typedef  unsigned char 			 uint8   ;
typedef  unsigned short int      uint16  ;
typedef  unsigned long  int      uint32  ;
typedef  signed char             sint8   ;
typedef  signed short   int      sint16  ;
typedef  signed long    int      sint32  ;
typedef  float                   float32 ;
typedef  double                  float64 ;
typedef  volatile unsigned char *vuint8  ;
typedef  void (*pf)(void)                ;
typedef  enum {
	E_OK,
	E_NOK,
	P_OUT_OF_RANGE,
	P_IS_NULL
}tenuErrorStatus;
/**************************************/
#endif /** End of STD_TYPES_H Gaurd */
