#include "main.h"
#include "usr_iwdg.h"

__IO uint32_t LsiFreq = 30000;

#ifdef ENABLE_IWDG

#if 0
void iwdg_handle(void)
{
    if(Flag_gd.need_feed_wdg == 1)
    {
        Flag_gd.need_feed_wdg = 0;
        WDR();
    }
}
#endif

void iwdg_init(void)
{
    /* Enable PWR Clock */
    RCC_EnableAPB1PeriphClk(RCC_APB1_PERIPH_PWR, ENABLE);
    DBG_ConfigPeriph(DBG_IWDG_STOP, ENABLE);

    /* Check if the system has resumed from IWDG reset */
    if (RCC_GetFlagStatus(RCC_CTRLSTS_FLAG_IWDGRSTF) != RESET) {
        /* IWDGRST flag set */
        log_info("reset by IWDG\n");
        /* Clear reset flags */
        RCC_ClrFlag();
    } else {
        /* IWDGRST flag is not set */
    }


    /* IWDG timeout equal to 250 ms (the timeout may varies due to LSI frequency
       dispersion) */
    /* Enable write access to IWDG_PR and IWDG_RLR registers */
    IWDG_WriteConfig(IWDG_WRITE_ENABLE);

    /* IWDG counter clock: LSI/128 = 30000/128 -> 4.27ms */
    IWDG_SetPrescalerDiv(IWDG_PRESCALER_DIV128);

    log_debug("LsiFreq is: %d\n", LsiFreq);
    /*
     * 4.27ms*61 = 260ms
     * 4.27ms*235 = 1003ms
     * 12位寄存器，最大: 0xFFF =4095
     */
    IWDG_CntReload(235);
    /* Reload IWDG counter */
    IWDG_ReloadKey();

    /* Enable IWDG (the LSI oscillator will be enabled by hardware) */
    IWDG_Enable();
}
#endif
