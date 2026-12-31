#include "usr_timer.h"

/******************************************************************************/

HZ_t HZ;


/**
 * @brief  Configures tim6 clocks.
 */
void TIM_Configuration(TIM_Module *TIMx, uint16_t PrescalerValue, uint16_t Period)
{
    TIM_TimeBaseInitType TIM_TimeBaseStructure;

    TIM_InitTimBaseStruct(&TIM_TimeBaseStructure);

    /* Time base configuration */
    TIM_TimeBaseStructure.Period = Period;
    TIM_TimeBaseStructure.Prescaler = 0;
    TIM_TimeBaseStructure.ClkDiv = 0;
    TIM_TimeBaseStructure.CntMode = TIM_CNT_MODE_UP;

    TIM_InitTimeBase(TIMx, &TIM_TimeBaseStructure);

    /* Prescaler configuration */
    TIM_ConfigPrescaler(TIMx, PrescalerValue, TIM_PSC_RELOAD_MODE_IMMEDIATE);

    /* TIMx enable update irq */
    TIM_ConfigInt(TIMx, TIM_INT_UPDATE, ENABLE);

    /* TIMx enable counter */
    TIM_Enable(TIMx, ENABLE);
}

/** 尽可能降低定时器时钟频率，减少功耗（电流消耗与定时器频率正比）*/
void timer_init(void)
{
    NVIC_InitType NVIC_InitStructure;

    /******************************* TIM6 init *******************************/
    /* System Clocks Configuration */
    {
        /* PCLK1 = HCLK */
        // RCC_ConfigPclk1(RCC_HCLK_DIV1);

        /* TIM6 clock enable */
        RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_TIM6, ENABLE);
    }

    /* NVIC Configuration */
    {
        /* Enable the TIM6 global Interrupt */
        NVIC_InitStructure.NVIC_IRQChannel = LPTIM_TIM6_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPriority = NVIC_IRQPRIORITY_TIME_PERIOD;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

        NVIC_Init(&NVIC_InitStructure);
    }

    /** TIM Configuration 定时器时钟100k，1000 -> 10ms */
    TIM_Configuration(TIM6, (SystemCoreClock / 100000) - 1, 10 * 100 - 1);

#if ENABLE_TIM8
    /******************************* TIM8 init *******************************/
    RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_TIM8, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = TIM8_BRK_UP_TRG_COM_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* TIM Configuration 定时器时钟1M, 1000000 -> 10ms/100hZ(实际约9.942ms) */
    TIM_Configuration(TIM8, (SystemCoreClock / 1000000) - 1, 10000 - 1);
#endif
}

void handler_1hz(void)
{
}

void handler_2hz(void)
{
}

/** 需要与电机动作同步的变量++，由systick变量同步，该变量电机动作时置零 */
void handler_sync_2hz(void)
{
}

void handler_10hz(void)
{
}

void handler_16hz(void)
{
}

void handler_100hz(void)
{
}

#if ENABLE_TIM8
void TIM8_BRK_UP_TRG_COM_IRQHandler(void)
{
    if (TIM_GetIntStatus(TIM8, TIM_INT_UPDATE) != RESET) {
        TIM_ClrIntPendingBit(TIM8, TIM_INT_UPDATE);
    }
}
#endif

#if 0
void LPTIM_TIM6_IRQHandler(void)
{

    if (TIM_GetIntStatus(TIM6, TIM_INT_UPDATE) != RESET) {
        TIM_ClrIntPendingBit(TIM6, TIM_INT_UPDATE);
    }
}
#endif
