/**
 *****************************************************************************
 *                            系统延时相关的函数
 * 详细说明请参考《Cortex-M3权威指南(中文)》第133 ~ 134页 第8章 SysTick定时器介绍
 *
 *                       (C) Copyright 2000-2020, ***
 *                            All Rights Reserved
 *****************************************************************************
 *
 *****************************************************************************
 **/

#ifndef _delay_h
#define _delay_h

/**
 ****************************** Support C++ **********************************
 **/
#ifdef __cplusplus
extern "C" {
#endif

// #define TICK_USE_INT              // 使用滴答定时器中断
#define RT_TICK_PER_SECOND 1000UL // 1kHz interrupts

/* Includes ------------------------------------------------------------------*/
#include "main.h"

//* Exported functions prototypes ---------------------------------------------*/
void delay_init(void);       // 初始化延时函数
void delay_us(uint32_t nus); // 延时n个us
void delay_ms(uint32_t nms); // 延时n个ms

void sdelay_10us(void);
void sdelay_1ms(void);
void sdelay_ms(uint32_t n_ms);

uint32_t get_tick(void);

/**
 ****************************** Support C++ **********************************
 **/
#ifdef __cplusplus
}
#endif

#endif
