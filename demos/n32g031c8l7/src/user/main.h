
#ifndef __MAIN_H__
#define __MAIN_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "n32g031.h"

#include "sys.h"
#include "log.h"
#include "delay.h"


#define CLI() __disable_irq()
#define SEI() __enable_irq()
#define NOP() __NOP()

static inline uint32_t sys_enter_critical(void)
{
    uint32_t primask;

    primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static inline void sys_exit_critical(uint32_t primask)
{
    if (primask == 0U) {
        __enable_irq();
    }
}
#define SYS_ENTER_CRITICAL()    sys_enter_critical()
#define SYS_EXIT_CRITICAL(mask) sys_exit_critical(mask)


#define IO_LED_BLUE             GPIOB, GPIO_PIN_1

#define LED_BULE_ON()           GPIO_WriteBit(IO_LED_BLUE, Bit_SET)
#define LED_BULE_OFF()          GPIO_WriteBit(IO_LED_BLUE, Bit_RESET)
#define LED_BULE_TOGGLE()       GPIO_TogglePin(IO_LED_BLUE)
#define LED_PULSE1() \
    LED_BULE_ON();   \
    LED_BULE_OFF()


#define MAKE_U16(MSB, LSB)           ((uint16_t)MSB << 8 | LSB)

#define NVIC_IRQPRIORITY_TIME_PERIOD 2 // 定时器周期中断

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H__ */
