#ifndef __USR_TIMER_H
#define __USR_TIMER_H


/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported macro ------------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/
// 系统定时器
#ifndef _SYSTIMER_STRUCT
#define _SYSTIMER_STRUCT
typedef struct SysTimer_Struct {
    uint32_t TickCount; // 10ms
                        // unsigned char TickFlag;
                        // unsigned char Tick_10ms;
                        // unsigned char Tick_100ms;
                        // unsigned char Tick_1s;
} SysTimerStruct;
#endif

#ifndef _FRTC_STRUCT
#define _FRTC_STRUCT
typedef struct RTC_Struct {
    unsigned char second;
    unsigned char min;
    unsigned char hour;
} RTC_t;
#endif

/* Exported defines ----------------------------------------------------------*/
/** 10ms计数单位 ↓ */
#define PERIOD_20_HZ 5   // 每50ms中断一次
#define PERIOD_10_HZ 10  //
#define PERIOD_2_HZ  50  //
#define PERIOD_1_HZ  100 //

#ifndef _HZ_STRUCT
#define _HZ_STRUCT
typedef struct HZ_Struct {
    volatile uint8_t counter_20hz;
    volatile uint8_t counter_10hz;
    volatile uint8_t counter_2hz;
    volatile uint8_t counter_1hz;
} HZ_t;
#endif

/* Exported defines ----------------------------------------------------------*/
extern SysTimerStruct sys_timer;
extern RTC_t rtc;
extern HZ_t HZ;

extern u16 tick;
extern u16 systick;

extern u8 timeflag;
extern u8 tflag;

/* Exported functions prototypes ---------------------------------------------*/
void timer_init(void);


#endif
