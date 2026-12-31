#include "usmart_test.h"

/* LED状态设置函数 */
void led_set(uint8_t sta)
{
    if (sta) {
        LED_BULE_ON();
    } else {
        LED_BULE_OFF();
    }
}

/* 函数参数调用测试函数 */
void test_fun(void (*ledset)(uint8_t), uint8_t sta)
{
    ledset(sta);
}
