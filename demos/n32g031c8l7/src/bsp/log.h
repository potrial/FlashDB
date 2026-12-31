#ifndef __LOG_H__
#define __LOG_H__

#ifndef LOG_ENABLE
#define LOG_ENABLE 1
#endif

//////////////////////////////////////////////////////////////////////////////
#if LOG_ENABLE
#include "n32g031.h"
#include <stdio.h>

#define LOG_RX_ENABLE
#define _USART1_COM_

#ifdef _USART1_COM_
#define USARTx            USART1
#define USARTx_CLK        RCC_APB2_PERIPH_USART1
#define USARTx_GPIO       GPIOA
#define USARTx_GPIO_CLK   RCC_APB2_PERIPH_GPIOA
#define USARTx_RxPin      GPIO_PIN_10
#define USARTx_TxPin      GPIO_PIN_9
#define USARTx_Rx_GPIO_AF GPIO_AF4_USART1
#define USARTx_Tx_GPIO_AF GPIO_AF4_USART1
#define GPIO_APBxClkCmd   RCC_EnableAPB2PeriphClk
#define USART_APBxClkCmd  RCC_EnableAPB2PeriphClk

#define USARTx_IRQHandler USART1_IRQHandler
#define USARTx_IRQn       USART1_IRQn
#endif

#ifdef _USART2_COM_
#define USARTx            USART2
#define USARTx_CLK        RCC_APB1_PERIPH_USART2
#define USARTx_GPIO       GPIOA
#define USARTx_GPIO_CLK   RCC_APB2_PERIPH_GPIOA
#define USARTx_RxPin      GPIO_PIN_3
#define USARTx_TxPin      GPIO_PIN_2
#define USARTx_Rx_GPIO_AF GPIO_AF4_USART2
#define USARTx_Tx_GPIO_AF GPIO_AF4_USART2
#define GPIO_APBxClkCmd   RCC_EnableAPB2PeriphClk
#define USART_APBxClkCmd  RCC_EnableAPB1PeriphClk

#define USARTx_IRQHandler USART1_2_IRQHandler
#define USARTx_IRQn       USART1_2_IRQn
#endif

#define LOG_NONE    0
#define LOG_ERROR   10
#define LOG_WARNING 20
#define LOG_INFO    30
#define LOG_DEBUG   40

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_DEBUG
#endif

#if LOG_LEVEL >= LOG_INFO
#define log_info(...) printf(__VA_ARGS__)
#else
#define log_info(...)
#endif

#if LOG_LEVEL >= LOG_ERROR
#define log_error(...) printf(__VA_ARGS__)
#else
#define log_error(...)
#endif

#if LOG_LEVEL >= LOG_WARNING
#define log_warning(...) printf(__VA_ARGS__)
#else
#define log_warning(...)
#endif

#if LOG_LEVEL >= LOG_DEBUG
#define log_debug(...) printf(__VA_ARGS__)
#else
#define log_debug(...)
#endif

#define USART_REC_LEN 200                     // 定义最大接收字节数 200
extern uint8_t g_usart_rx_buf[USART_REC_LEN]; /* 接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 */
extern uint16_t g_usart_rx_sta;               /* 接收状态标记 */

void log_init(void);

//////////////////////////////////////////////////////////////////////////////
#else /* !LOG_ENABLE */

#define log_info(...)
#define log_warning(...)
#define log_error(...)
#define log_debug(...)
#define log_init()

#endif
//////////////////////////////////////////////////////////////////////////////

#define log_func() log_debug("call %s\r\n", __FUNCTION__)
void print_hex(char *desc, uint8_t *buf, uint16_t len);

#endif /* __LOG_H__ */
