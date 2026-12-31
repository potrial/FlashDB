/**
  *****************************************************************************
  *                            系统设置相关的函数
  *
  *                         ※※※ 根据STM32F030裁剪 ※※※
  *
  *                       (C) Copyright 2000-2020, ***
  *                            All Rights Reserved
  *****************************************************************************

  *****************************************************************************
**/

#ifndef _sys_h
#define _sys_h


/**
 ****************************** Support C++ **********************************
 **/
#ifdef __cplusplus
extern "C" {
#endif
/**
 *****************************************************************************
 **/

/******************************************************************************
                                  外部函数头文件
******************************************************************************/

#include "stdio.h" //printf函数头文件
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "n32g031.h"


/*
 * 为方便 VScode 阅读代码，打开下面的宏
 * 编译时关闭，因为此宏已在MDK编译器中定义
 */
#define STM32F030

//
// 定义MCU类型
//
#define STM32F0xx (0x00)
#define STM32F1xx (0x01)
#define STM32F2xx (0x02)
#define STM32F3xx (0x03)
#define STM32F4xx (0x04)
#define STM32F7xx (0x05)

/*!< ****************************************************** */
/*!<                 STM32F0xx Series chips                 */
/*!< ****************************************************** */
#if defined(STM32F030) || defined(STM32F031) ||     \
    defined(STM32F051) ||                           \
    defined(STM32F072) ||                           \
    defined(STM32F042) ||                           \
    defined(STM32F091) ||                           \
    defined(STM32F070xB) || defined(STM32F070x6) || \
    defined(STM32F030xC)
// #include "stm32f0xx.h"
#define __STMCU_TYPE_X (STM32F0xx)
#endif


/******************************************************************************
                              位带操作相关宏定义
                       参考《CM3权威指南》第87 ~ 92页
******************************************************************************/

/*!< ****************************************************** */
/*!<                 STM32F0xx Series chips                 */
/*!<                 STM32F30x Series chips                 */
/*!< ****************************************************** */
#if ((__STMCU_TYPE_X == STM32F0xx) || (__STMCU_TYPE_X == STM32F3xx))

typedef struct
{
    unsigned short int b0 : 1;
    unsigned short int b1 : 1;
    unsigned short int b2 : 1;
    unsigned short int b3 : 1;
    unsigned short int b4 : 1;
    unsigned short int b5 : 1;
    unsigned short int b6 : 1;
    unsigned short int b7 : 1;
    unsigned short int b8 : 1;
    unsigned short int b9 : 1;
    unsigned short int b10 : 1;
    unsigned short int b11 : 1;
    unsigned short int b12 : 1;
    unsigned short int b13 : 1;
    unsigned short int b14 : 1;
    unsigned short int b15 : 1;
} REG16_TypeDef;

/*!< ****************************************************** */
/*!<                 STM32F0xx Series chips                 */
/*!<                 STM32F10x Series chips                 */
/*!<                 STM32F4xx Series chips                 */
/*!< ****************************************************** */
#elif ((__STMCU_TYPE_X == STM32F1xx) || (__STMCU_TYPE_X == STM32F4xx))

#define BITBAND(addr, bitnum)  ((addr & 0xF0000000) + 0x2000000 + ((addr & 0xFFFFF) << 5) + (bitnum << 2))
#define MEM_ADDR(addr)         *((volatile unsigned long *)(addr))
#define BIT_ADDR(addr, bitnum) MEM_ADDR(BITBAND(addr, bitnum))

#endif

/******************************************************************************
                                  GPIO地址映射
                          基地址加上寄存器偏移地址组成
******************************************************************************/

/*!< ****************************************************** */
/*!<                 STM32F0xx Series chips                 */
/*!<                 STM32F30x Series chips                 */
/*!< ****************************************************** */
#if ((__STMCU_TYPE_X == STM32F0xx) || (__STMCU_TYPE_X == STM32F3xx))

#define GPIOA_ODR_Addr (GPIOA_BASE + 0x14) // 0x48000014
#define GPIOB_ODR_Addr (GPIOB_BASE + 0x14) // 0x48000414
#define GPIOC_ODR_Addr (GPIOC_BASE + 0x14) // 0x48000814
#define GPIOD_ODR_Addr (GPIOD_BASE + 0x14) // 0x48000C14
#define GPIOE_ODR_Addr (GPIOE_BASE + 0x14) // 0x48001014
#define GPIOF_ODR_Addr (GPIOF_BASE + 0x14) // 0x48001414

#define GPIOA_IDR_Addr (GPIOA_BASE + 0x10) // 0x48000010
#define GPIOB_IDR_Addr (GPIOB_BASE + 0x10) // 0x48000410
#define GPIOC_IDR_Addr (GPIOC_BASE + 0x10) // 0x48000810
#define GPIOD_IDR_Addr (GPIOD_BASE + 0x10) // 0x48000C10
#define GPIOE_IDR_Addr (GPIOE_BASE + 0x10) // 0x48001010
#define GPIOF_IDR_Addr (GPIOF_BASE + 0x10) // 0x48001410

/*!< ****************************************************** */
/*!<                 STM32F10x Series chips                 */
/*!< ****************************************************** */
#elif (__STMCU_TYPE_X == STM32F1xx)

#define GPIOA_ODR_Addr (GPIOA_BASE + 0x0C) // 0x4001080C
#define GPIOB_ODR_Addr (GPIOB_BASE + 0x0C) // 0x40010C0C
#define GPIOC_ODR_Addr (GPIOC_BASE + 0x0C) // 0x4001100C
#define GPIOD_ODR_Addr (GPIOD_BASE + 0x0C) // 0x4001140C
#define GPIOE_ODR_Addr (GPIOE_BASE + 0x0C) // 0x4001180C
#define GPIOF_ODR_Addr (GPIOF_BASE + 0x0C) // 0x40011A0C
#define GPIOG_ODR_Addr (GPIOG_BASE + 0x0C) // 0x40011E0C

#define GPIOA_IDR_Addr (GPIOA_BASE + 0x08) // 0x40010808
#define GPIOB_IDR_Addr (GPIOB_BASE + 0x08) // 0x40010C08
#define GPIOC_IDR_Addr (GPIOC_BASE + 0x08) // 0x40011008
#define GPIOD_IDR_Addr (GPIOD_BASE + 0x08) // 0x40011408
#define GPIOE_IDR_Addr (GPIOE_BASE + 0x08) // 0x40011808
#define GPIOF_IDR_Addr (GPIOF_BASE + 0x08) // 0x40011A08
#define GPIOG_IDR_Addr (GPIOG_BASE + 0x08) // 0x40011E08

/*!< ****************************************************** */
/*!<                 STM32F4xx Series chips                 */
/*!< ****************************************************** */
#elif (__STMCU_TYPE_X == STM32F4xx)

#define GPIOA_ODR_Addr (GPIOA_BASE + 0x14) // 0x40020014
#define GPIOB_ODR_Addr (GPIOB_BASE + 0x14) // 0x40020414
#define GPIOC_ODR_Addr (GPIOC_BASE + 0x14) // 0x40020814
#define GPIOD_ODR_Addr (GPIOD_BASE + 0x14) // 0x40020C14
#define GPIOE_ODR_Addr (GPIOE_BASE + 0x14) // 0x40021014
#define GPIOF_ODR_Addr (GPIOF_BASE + 0x14) // 0x40021414
#define GPIOG_ODR_Addr (GPIOG_BASE + 0x14) // 0x40021814

#define GPIOA_IDR_Addr (GPIOA_BASE + 0x10) // 0x40020010
#define GPIOB_IDR_Addr (GPIOB_BASE + 0x10) // 0x40020410
#define GPIOC_IDR_Addr (GPIOC_BASE + 0x10) // 0x40020810
#define GPIOD_IDR_Addr (GPIOD_BASE + 0x10) // 0x40020C10
#define GPIOE_IDR_Addr (GPIOE_BASE + 0x10) // 0x40021010
#define GPIOF_IDR_Addr (GPIOF_BASE + 0x10) // 0x40021410
#define GPIOG_IDR_Addr (GPIOG_BASE + 0x10) // 0x40021810

#endif

/******************************************************************************
                       实现单一IO操作，类似于51的IO操作
                              n值要小于IO具体数目
******************************************************************************/

/*!< ****************************************************** */
/*!<                 STM32F0xx Series chips                 */
/*!<                 STM32F30x Series chips                 */
/*!< ****************************************************** */
#if ((__STMCU_TYPE_X == STM32F0xx) || (__STMCU_TYPE_X == STM32F3xx))

#define PAout ((volatile REG16_TypeDef *)GPIOA_ODR_Addr)
#define PAin  ((volatile REG16_TypeDef *)GPIOA_IDR_Addr)

#define PBout ((volatile REG16_TypeDef *)GPIOB_ODR_Addr)
#define PBin  ((volatile REG16_TypeDef *)GPIOB_IDR_Addr)

#define PCout ((volatile REG16_TypeDef *)GPIOC_ODR_Addr)
#define PCin  ((volatile REG16_TypeDef *)GPIOC_IDR_Addr)

#define PDout ((volatile REG16_TypeDef *)GPIOD_ODR_Addr)
#define PDin  ((volatile REG16_TypeDef *)GPIOD_IDR_Addr)

#define PEout ((volatile REG16_TypeDef *)GPIOE_ODR_Addr)
#define PEin  ((volatile REG16_TypeDef *)GPIOE_IDR_Addr)

#define PFout ((volatile REG16_TypeDef *)GPIOF_ODR_Addr)
#define PFin  ((volatile REG16_TypeDef *)GPIOF_IDR_Addr)

/*!< ****************************************************** */
/*!<                 STM32F10x Series chips                 */

/*!<                 STM32F4xx Series chips                 */
/*!< ****************************************************** */
#elif ((__STMCU_TYPE_X == STM32F1xx) || (__STMCU_TYPE_X == STM32F4xx))

#define PAout(n) BIT_ADDR(GPIOA_ODR_Addr, n) // 输出
#define PAin(n)  BIT_ADDR(GPIOA_IDR_Addr, n) // 输入

#define PBout(n) BIT_ADDR(GPIOB_ODR_Addr, n) // 输出
#define PBin(n)  BIT_ADDR(GPIOB_IDR_Addr, n) // 输入

#define PCout(n) BIT_ADDR(GPIOC_ODR_Addr, n) // 输出
#define PCin(n)  BIT_ADDR(GPIOC_IDR_Addr, n) // 输入

#define PDout(n) BIT_ADDR(GPIOD_ODR_Addr, n) // 输出
#define PDin(n)  BIT_ADDR(GPIOD_IDR_Addr, n) // 输入

#define PEout(n) BIT_ADDR(GPIOE_ODR_Addr, n) // 输出
#define PEin(n)  BIT_ADDR(GPIOE_IDR_Addr, n) // 输入

#define PFout(n) BIT_ADDR(GPIOF_ODR_Addr, n) // 输出
#define PFin(n)  BIT_ADDR(GPIOF_IDR_Addr, n) // 输入

#define PGout(n) BIT_ADDR(GPIOG_ODR_Addr, n) // 输出
#define PGin(n)  BIT_ADDR(GPIOG_IDR_Addr, n) // 输入

#endif


/******************************************************************************
                               外部调用功能函数
******************************************************************************/
extern void SystemNVICReset(void);


/**
 ****************************** Support C++ **********************************
 **/
#ifdef __cplusplus
}
#endif
/**
 *****************************************************************************
 **/


#endif
