#include "main.h"

void SystemNVICReset(void)
{
    __disable_irq();
    log_info("***** NVIC system reset! *****\r\n");
    NVIC_SystemReset();
}
