/**
 *****************************************************************************
 *                            系统延时相关的函数
 *
 *                       (C) Copyright 2000-2020, ***
 *                            All Rights Reserved
 *****************************************************************************
 *
 *****************************************************************************
 **/

#include "delay.h"
#include "usr_iwdg.h"

/******************************************************************************
  定义计算变量
******************************************************************************/

#ifdef TICK_USE_INT
volatile static uint32_t tick;
#else
static uint16_t fac_ms = 0; // ms延时倍乘数
#endif
static uint8_t fac_us = 0; // us延时倍乘数

/**
 *****************************************************************************
 * @Name   : 初始化延时函数
 *
 * @Brief  :
 *
 * @Input  : none
 *
 * @Output : none
 *
 * @Return : none
 *****************************************************************************
 **/
void delay_init(void)
{
#ifdef TICK_USE_INT
    /** 不分频，SysTick时钟为HCLK */
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK);
    if (SysTick_Config(SystemCoreClock / RT_TICK_PER_SECOND)) {
        while (1) {
        }
    }
    fac_us = SystemCoreClock / 1000000;
#else
    /** 分频，SysTick时钟为HCLK / 8 */
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8); // 选择外部时钟 HCLK / 8
    fac_us = SystemCoreClock / 8000000;                   // 系统时钟的 1/8
    fac_ms = (uint16_t)fac_us * 1000;                     // ms需要的SysTick时钟数
#endif
}

/**
 *****************************************************************************
 * @Name   : 延时n个us
 *
 * @Brief  : 必须保证 nus<=（2^24） /fac_us
 *
 * @Input  : nus：要延时的us数
 *
 * @Output : none
 *
 * @Return : none
 *****************************************************************************
 **/
void delay_us(uint32_t nus)
{
#ifdef TICK_USE_INT
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;
    uint32_t reload = SysTick->LOAD;

    /* 获得延时经过的 tick 数 */
    // ticks = nus * reload / (1000000 / RT_TICK_PER_SECOND); // 此句20us(N32G031,48M)
    ticks = nus * fac_us;

    /* 获得当前时间 */
    told = SysTick->VAL;
    while (1) {
        /* 循环获得当前时间，直到达到指定的时间后退出循环 */
        tnow = SysTick->VAL;
        if (tnow != told) {
            WDR();
            if (tnow < told) {
                tcnt += told - tnow;
            } else {
                tcnt += reload - tnow + told;
            }
            told = tnow;
            if (tcnt >= ticks) {
                break;
            }
        }
    }
#else
    uint32_t temp = 0;

    if (nus == 0) {
        return;
    }

    SysTick->LOAD = nus * fac_us;             // 时间加载
    SysTick->VAL = 0x00;                      // 清空计数器
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk; // 开始倒数
    do {
        temp = SysTick->CTRL;
    } while (temp & 0x01 && !(temp & (1 << 16))); // 等待时间到达
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭计数器
    SysTick->VAL = 0x00;                       // 清空计数器
#endif
}

#ifndef TICK_USE_INT
/**
 *****************************************************************************
 * @Name   : 延时n个ms
 *
 * @Brief  : 1、SysTick->LOAD为24位寄存器,所以,最大延时为:
 *              nms <= 0xffffff*8*1000/SYSCLK
 *              SYSCLK单位为Hz,nms单位为ms
 *
 * 			 nms的范围 0 ~ 1864(72M情况下)
 * 		   nms的范围 0 ~ 2796(48M情况下)
 *
 * @Input  : nms：要延时的ms数
 *
 * @Output : none
 *
 * @Return : none
 *****************************************************************************
 **/
static void delay_max_2796ms(uint32_t nms)
{
    uint32_t temp;

    if (nms == 0) {
        return;
    }

    SysTick->LOAD = (uint32_t)nms * fac_ms;   // 时间加载(SysTick->LOAD为24bit)
    SysTick->VAL = 0x00;                      // 清空计数器
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk; // 开始倒数
    do {
        temp = SysTick->CTRL;
        WDR();
    } while (temp & 0x01 && !(temp & (1 << 16))); // 等待时间到达
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭计数器
    SysTick->VAL = 0x00;                       // 清空计数器
}
#endif

void delay_ms(uint32_t nms)
{
#ifdef TICK_USE_INT
#if 1
    uint32_t tickstart = 0;
    tickstart = get_tick();
    while ((get_tick() - tickstart) < nms) {
        WDR();
    }
#else
    uint32_t i = 0;
    for (i = 0; i < count; i++) {
        /* 1ms延时 */
        delay_us(1000);
    }
#endif
#else
    uint32_t i = 0;
    uint32_t z = 0; // 1000ms 的整数倍
    uint32_t y = 0; // 1000ms 的余数

    if (nms == 0) {
        return;
    }

    z = nms / 1000;
    y = nms % 1000;

    for (i = 0; i < z; i++) {
        delay_max_2796ms(1000);
    }

    delay_max_2796ms(y);
#endif
}

/** PS:
 * 48M HSI
 * 18个NOP，无for: 1us
 */
void sdelay_1us(void)
{
    __NOP();
    __NOP();
    __NOP();
    __NOP();

    __NOP();
    __NOP();
    __NOP();
    __NOP();

    __NOP();
    __NOP();
    __NOP();
    __NOP();

    __NOP();
    __NOP();
    __NOP();
    __NOP();

    __NOP();
    __NOP();
}


/**
 * 48M主频 优化级别L0
 * 不使用 __NOP();
 */
void sdelay_1ms(void)
{
    uint32_t count = 0;
    for (count = 6390; count > 0; count--) {
        WDR();
    }
}

/**
 * 630: ~100us
 * 60:  ~10us
 */
void sdelay_10us(void)
{
    uint32_t count = 0;
    for (count = 60; count > 0; count--) {
        ;
    }
}

void sdelay_ms(uint32_t n_ms)
{
    uint32_t i;
    for (i = 0; i < n_ms; i++) {
        sdelay_1ms();
    }
}


#ifdef TICK_USE_INT
static void tick_inc(void)
{
    tick++;
}

uint32_t get_tick(void)
{
    return tick;
}

void SysTick_Handler(void) /** PS: 1ms 中断周期 */
{
    tick_inc();
}

#endif
