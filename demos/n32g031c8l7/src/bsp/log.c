#include "main.h"

#if LOG_ENABLE

#include "n32g031.h"
#include "n32g031_gpio.h"
#include "n32g031_rcc.h"
#include "n32g031_usart.h"

#ifdef LOG_RX_ENABLE
/* 接收缓冲, 最大USART_REC_LEN个字节. */
uint8_t g_usart_rx_buf[USART_REC_LEN];

/*  接收状态
 *  bit15，      接收完成标志
 *  bit14，      接收到0x0d
 *  bit13~0，    接收到的有效字节数目
 */
uint16_t g_usart_rx_sta = 0;
#endif

/******************************************************************************************
 * 使用 MicroLIB 测试发现printf格式化打印时间明显变长
 * eg.
 * 执行：log_debug("%08X ", a);
 * a为0时，执行时间，780us，a非0时，执行时间，1171us
 *
 * 不使用 MicroLIB a为0和非0时，执行时间相同，都是780us
 */
#if 0
/* 加入以下代码, 支持printf函数, 而不需要选择use MicroLIB */

#if (__ARMCC_VERSION >= 6010050) /* 使用AC6编译器时 */
__asm(".global __use_no_semihosting\n\t"); /* 声明不使用半主机模式 */
__asm(".global __ARM_use_no_argv \n\t");   /* AC6下需要声明main函数为无参数格式，否则部分例程可能出现半主机模式 */

#else
/* 使用AC5编译器时, 要在这里定义__FILE 和 不使用半主机模式 */
#pragma import(__use_no_semihosting)

struct __FILE {
    int handle;
    /* Whatever you require here. If the only file you are using is */
    /* standard output using printf() for debugging, no file handling */
    /* is required. */
};

#endif

/* 不使用半主机模式，至少需要重定义_ttywrch\_sys_exit\_sys_command_string函数,以同时兼容AC6和AC5模式 */
int _ttywrch(int ch)
{
    ch = ch;
    return ch;
}

/* 定义_sys_exit()以避免使用半主机模式 */
void _sys_exit(int x)
{
    x = x;
}

char *_sys_command_string(char *cmd, int len)
{
    return NULL;
}

/* FILE 在 stdio.h里面定义. */
FILE __stdout;

#endif

/* MDK下需要重定义fputc函数, printf函数最终会通过调用fputc输出字符串到串口 */
/* retarget the C library printf function to the USART */
int fputc(int ch, FILE *f)
{
    USART_SendData(USARTx, (uint8_t)ch);
    while (USART_GetFlagStatus(USARTx, USART_FLAG_TXDE) == RESET)
        ;

    return (ch);
}
/******************************************************************************************/

/**
 * @brief  Configures the different GPIO ports.
 */
void Log_GPIO_Configuration(void)
{
    GPIO_InitType GPIO_InitStructure;

    /* Initialize GPIO_InitStructure */
    GPIO_InitStruct(&GPIO_InitStructure);

    /* Configure USARTx Tx as alternate function push-pull */
    GPIO_InitStructure.Pin = USARTx_TxPin;
    GPIO_InitStructure.GPIO_Mode = GPIO_MODE_AF_PP;
    GPIO_InitStructure.GPIO_Alternate = USARTx_Tx_GPIO_AF;
    GPIO_InitPeripheral(USARTx_GPIO, &GPIO_InitStructure);

#ifdef LOG_RX_ENABLE
    /* Configure USARTx Rx as alternate function push-pull */
    GPIO_InitStructure.Pin = USARTx_RxPin;
    GPIO_InitStructure.GPIO_Alternate = USARTx_Rx_GPIO_AF;
    GPIO_InitPeripheral(USARTx_GPIO, &GPIO_InitStructure);
#endif
}

void log_init(void)
{
    USART_InitType USART_InitStructure;
    NVIC_InitType NVIC_InitStructure;

    GPIO_APBxClkCmd(USARTx_GPIO_CLK | RCC_APB2_PERIPH_GPIOB, ENABLE);
    USART_APBxClkCmd(USARTx_CLK, ENABLE);

    Log_GPIO_Configuration();

#ifdef LOG_RX_ENABLE
    /* Enable the USARTz Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel = USARTx_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
#endif

    /* USARTy and USARTz configuration ------------------------------------------------------*/
    USART_InitStructure.BaudRate = 115200;
    USART_InitStructure.WordLength = USART_WL_8B;
    USART_InitStructure.StopBits = USART_STPB_1;
    USART_InitStructure.Parity = USART_PE_NO;
    USART_InitStructure.HardwareFlowControl = USART_HFCTRL_NONE;
    USART_InitStructure.Mode = USART_MODE_RX | USART_MODE_TX;

    /* Configure USARTx */
    USART_Init(USARTx, &USART_InitStructure);
    /* Enable the USARTx */
    USART_Enable(USARTx, ENABLE);

#ifdef LOG_RX_ENABLE
    // 打开接收中断
    USART_ConfigInt(USARTx, USART_INT_RXDNE, ENABLE);
    USART_ConfigInt(USARTx, USART_INT_IDLEF, ENABLE);
#endif
}

void print_hex(char *desc, uint8_t *buf, uint16_t len)
{
    uint16_t i;
    if (buf == NULL || len == 0) {
        log_debug("print hex para invalid!\n");
        return;
    }

    log_debug("%s\n", desc);
    for (i = 0; i < len; i++) {
        log_debug("%02X ", buf[i]);
        if ((i + 1) % 16 == 0) {
            log_debug("\n");
        }
    }
    log_debug("\n");
}

#ifdef LOG_RX_ENABLE
void USARTx_IRQHandler(void)
{
    uint8_t Res;

    if (USART_GetIntStatus(USARTx, USART_INT_RXDNE) != RESET) {
        /* Read one byte from the receive w_data register */
        Res = USART_ReceiveData(USARTx);

        if ((g_usart_rx_sta & 0x8000) == 0) // 接收未完成
        {
            if (g_usart_rx_sta & 0x4000) // 接收到了0x0d
            {
                if (Res != 0x0a)
                    g_usart_rx_sta = 0; // 接收错误,重新开始
                else
                    g_usart_rx_sta |= 0x8000; // 接收完成了
            } else                            // 还没收到0X0D
            {
                if (Res == 0x0d)
                    g_usart_rx_sta |= 0x4000;
                else {
                    g_usart_rx_buf[g_usart_rx_sta & 0X3FFF] = Res;
                    g_usart_rx_sta++;
                    if (g_usart_rx_sta > (USART_REC_LEN - 1))
                        g_usart_rx_sta = 0; // 接收数据错误,重新开始接收
                }
            }
        }
    }
    if (USART_GetIntStatus(USARTx, USART_INT_IDLEF) != RESET) {
        Res = USART_ReceiveData(USARTx);
        g_usart_rx_sta |= 0x8000; // 接收完成了
    }
}
#endif

#endif // LOG_ENABLE
