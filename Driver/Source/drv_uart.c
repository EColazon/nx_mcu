/******************************************************************************
        Copyright (C), 20240130, yunjian.
 ------------------------------------------------------------------------------
 File Name     : uart.c
 Author        : zhangxin
 Date Created  : 2024/2/21
 Description   : 串口处理文件
   
 ------------------------------------------------------------------------------
 Modification History:
 DATE         NAME            DESCRIPTION
 2024/2/21     zhangxin       add new
 ------------------------------------------------------------------------------
******************************************************************************/
#include "common.h"

#pragma import(__use_no_semihosting)
void _sys_exit(int x) 
{ 
	x = x; 
}        

struct __FILE 
{ 
	int handle; 
}; 
FILE __stdout;

/* retarget the C library printf function to the USART */
int fputc(int ch, FILE *f)
{
    usart_data_transmit(USART0, (uint8_t)ch);
    while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
    return ch;
}

CIRCULAR_QUEUE_S g_stCqUart0Recv;
uint8_t g_uiCqUart0RecvBuff[USART_BUFF_MAX];

CIRCULAR_QUEUE_S g_stCqUart1Recv;
uint8_t g_uiCqUart1RecvBuff[USART_BUFF_MAX];
/*****************************************************************************
  Func Name    : drv_uart_enable_it
  Date Created : 2024/2/21
  Author       : zhangxin
  Description  : 使能UART中断
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void drv_uart_enable_it (void)
{
    circular_queue_init(&g_stCqUart0Recv, g_uiCqUart0RecvBuff, USART_BUFF_MAX);
    nvic_irq_enable (USART0_IRQn, 0, 0);
    usart_interrupt_enable (USART0, USART_INT_RBNE);
    circular_queue_init(&g_stCqUart1Recv, g_uiCqUart1RecvBuff, USART_BUFF_MAX);
    nvic_irq_enable (USART1_IRQn, 0, 0);
    usart_interrupt_enable (USART1, USART_INT_RBNE);
    return;
}

/*****************************************************************************
  Func Name    : drv_uart_manage
  Date Created : 2024/2/21
  Author       : zhangxin
  Description  : 命令行管理
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void drv_uart_manage (void)
{
    uint8_t t_data_nums0 = 0;
    uint8_t t_data0 = 0;
    uint8_t t_data_nums1 = 0;
    uint8_t t_data1 = 0;
    uint8_t i;

    t_data_nums0 = g_stCqUart0Recv.length;
    for (i = 0; i < t_data_nums0; i++)
    {
        if (CQ_STATUS_IS_EMPTY != circular_queue_out(&g_stCqUart0Recv, &t_data0))
            //shell(t_data0);

        {
            // 将USART0接收的数据通过USART1发送
            usart_data_transmit(USART1, (uint8_t)t_data0);
            while(RESET == usart_flag_get(USART1, USART_FLAG_TBE));
        }
    }

    t_data_nums1 = g_stCqUart1Recv.length;
    for (i = 0; i < t_data_nums1; i++)
    {
        if (CQ_STATUS_IS_EMPTY != circular_queue_out(&g_stCqUart1Recv, &t_data1))
        {
            // 将USART1接收的数据通过USART0发送
            usart_data_transmit(USART0, (uint8_t)t_data1);
            while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
        }
    }
    
    return;
}

/*****************************************************************************
  Func Name    : drv_uartx_init
  Date Created : 2024/2/26
  Author       : zhangxin
  Description  : UART初始化
  Input        : DRV_UART_CONF_S stDrvUartConf  
  Return       : void
  Caution      : 
*****************************************************************************/
void drv_uartx_init(DRV_UART_CONF_S stDrvUartConf)
{
    /* enable GPIO clock */
    rcu_periph_clock_enable(stDrvUartConf.enRcuGpio);
    /* enable USART clock */
    rcu_periph_clock_enable(stDrvUartConf.enRcuUart);
    //gpio_pin_remap_config(GPIO_USART0_REMAP, ENABLE);
    /* connect port to USARTx_Tx */
    gpio_init(stDrvUartConf.uiGPIOx, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, stDrvUartConf.uiTxPin);
    /* connect port to USARTx_Rx */
    gpio_init(stDrvUartConf.uiGPIOx, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ,stDrvUartConf.uiRxPin);
    /* USART configure */
    usart_deinit(stDrvUartConf.uiUartx);
    usart_baudrate_set(stDrvUartConf.uiUartx, stDrvUartConf.uiBaudval);
    usart_word_length_set(stDrvUartConf.uiUartx, USART_WL_8BIT);
    usart_stop_bit_set(stDrvUartConf.uiUartx, USART_STB_1BIT);
    usart_parity_config(stDrvUartConf.uiUartx, USART_PM_NONE);
    usart_hardware_flow_rts_config(stDrvUartConf.uiUartx, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(stDrvUartConf.uiUartx, USART_CTS_DISABLE);
    usart_transmit_config(stDrvUartConf.uiUartx, USART_TRANSMIT_ENABLE);
    usart_receive_config(stDrvUartConf.uiUartx, USART_RECEIVE_ENABLE);
    usart_enable(stDrvUartConf.uiUartx);
}

/*****************************************************************************
  Func Name    : drv_uart_init
  Date Created : 2024/2/26
  Author       : zhangxin
  Description  : UART初始化
  Input        : void
  Return       : void
  Caution      : 
*****************************************************************************/
void drv_uart_init(void)
{
    DRV_UART_CONF_S stDrvUart0Conf = {
        .enRcuGpio = RCU_GPIOA,
        .enRcuUart = RCU_USART0,
        .uiGPIOx   = GPIOA,
        .uiTxPin   = GPIO_PIN_9,
        .uiRxPin   = GPIO_PIN_10,
        .uiUartx   = USART0,
        .uiBaudval = 115200
    };
    drv_uartx_init(stDrvUart0Conf);

    DRV_UART_CONF_S stDrvUart1Conf = {
        .enRcuGpio = RCU_GPIOA,
        .enRcuUart = RCU_USART1,
        .uiGPIOx   = GPIOA,
        .uiTxPin   = GPIO_PIN_2,
        .uiRxPin   = GPIO_PIN_3,
        .uiUartx   = USART1,
        .uiBaudval = 115200
    };
    drv_uartx_init(stDrvUart1Conf);
    //shell_init();
    drv_uart_enable_it (); 
    return;
}

/*****************************************************************************
  Func Name    : USART0_IRQHandler
  Date Created : 2024/2/26
  Author       : zhangxin
  Description  : UART0中断处理函数
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void USART0_IRQHandler(void)
{
    uint8_t ch;

    if (RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE))
	{
	    usart_interrupt_flag_clear (USART0, USART_INT_FLAG_RBNE);
        
        /* receive data */
        ch = usart_data_receive(USART0);
        circular_queue_in(&g_stCqUart0Recv, ch);
    }
}

/*****************************************************************************
  Func Name    : USART1_IRQHandler
  Date Created : 2024/2/26
  Author       : zhangxin
  Description  : UART1中断处理函数
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void USART1_IRQHandler(void)
{
    uint8_t ch;

    if (RESET != usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE))
	{
	    usart_interrupt_flag_clear (USART1, USART_INT_FLAG_RBNE);
        
        /* receive data */
        ch = usart_data_receive(USART1);
        circular_queue_in(&g_stCqUart1Recv, ch);
    }
}



