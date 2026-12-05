/*******************************************/
/**desc   :         BIT MATH HEADER FILE   */
/**Author :         Yousef Ahmed Shama     */
/**date   :         28 June 2024           */
/** version:        1.2V                   */
/*******************************************/

#ifndef BIT_MATH_H
#define BIT_MATH_H
/************************************************/
#define SET_BIT(REG,BIT_NO) REG |= (1<<(BIT_NO))  
#define CLR_BIT(REG,BIT_NO) REG &= ~(1<<(BIT_NO))
#define TGL_BIT(REG,BIT_NO) REG ^= (1<<(BIT_NO))
#define GET_BIT(REG,BIT_NO) (((REG)>>(BIT_NO))&1)
#define PUT_BIT(REG,BIT_NO,BIT_value) REG=(REG & ~(!BIT_value<<BIT_NO))|(BIT_value<<BIT_NO)
/****************************************************/
#endif





