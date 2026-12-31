#include "main.h"

#include "./USMART/usmart.h"
#include "usr_iwdg.h"

void gpio_init_one_io(GPIO_Module *GPIOx, uint32_t Pin, GPIO_InitType *GPIO_InitStruct)
{
    GPIO_InitStruct->Pin = Pin;
    GPIO_InitPeripheral(GPIOx, GPIO_InitStruct);
}

void LED_init(void)
{
    GPIO_InitType GPIO_InitStructure;

    GPIO_APBxClkCmd(RCC_APB2_PERIPH_GPIOA |
                        RCC_APB2_PERIPH_GPIOB |
                        RCC_APB2_PERIPH_GPIOF |
                        RCC_APB2_PERIPH_GPIOC,
                    ENABLE);

    GPIO_InitStruct(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_SPEED_HIGH;
    gpio_init_one_io(IO_LED_BLUE, &GPIO_InitStructure);
}

/** PS:  */
uint32_t is_irq_disabled(void)
{
    return __get_PRIMASK(); // 返回非零值(1)表示中断已关闭
}

void board_init(void)
{
    delay_init();

    log_init();
    usmart_dev.init(48); /* 初始化USMART */

    iwdg_init();
    LED_init();

    log_debug("\n\n----------- SystemClk: %dHz -----------\n\n", SystemCoreClock);
    delay_ms(500);
}

/**
 * @brief  Main program
 */
int main(void)
{
    board_init();

    log_debug("\n\n----------------- N32 FlashDB EE V1.0.0 -----------------\n\n");

    while (1) {
        delay_ms(100);
        usmart_dev.scan();
    }
}

#ifdef USE_FULL_ASSERT
//__WEAK
void assert_failed(const uint8_t *expr, const uint8_t *file, uint32_t line)
{
    log_error("assertion failed: `%s` at %s:%d", expr, file, line);
    while (1) {
    }
}
#endif // USE_FULL_ASSERT

/**
 * @}
 */

/**
 * @}
 */
