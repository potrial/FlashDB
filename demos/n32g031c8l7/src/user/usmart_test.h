#ifndef _USMART_TEST_H_
#define _USMART_TEST_H_
#include "main.h"

extern void led_set(uint8_t sta);
extern void test_fun(void (*ledset)(uint8_t), uint8_t sta);

#endif
