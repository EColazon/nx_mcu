/******************************************************************************
        Copyright (C), 20240130, yunjian.
 ------------------------------------------------------------------------------
 File Name     : uart.c
 Author        : zhangxin
 Date Created  : 2024/2/21
 Description   : 串口处理文件（DMA转发模式）
   
 ------------------------------------------------------------------------------
 Modification History:
 DATE         NAME            DESCRIPTION
 2024/2/21     zhangxin       add new
 2024/3/28     zhangxin       修改为DMA转发模式
 2024/4/15     zhangxin       修正DMA通道分配（根据GD32F30x手册）
 ------------------------------------------------------------------------------
******************************************************************************/
#include "common.h"
#include "gd32f30x_dma.h"

#pragma import(__use_no_semihosting)
void _sys_exit(int x) 
{ 
    (void)x; // 避免未使用参数警告
}        

struct __FILE 
{ 
    int handle; 
}; 
FILE __stdout;

/* 重定向printf到USART0 */
int fputc(int ch, FILE *f)
{
    (void)f; // 避免未使用参数警告
    usart_data_transmit(USART0, (uint8_t)ch);
    while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
    return ch;
}

/* DMA缓冲区定义 */
#define DMA_BUFFER_SIZE 64
__attribute__((aligned(4))) uint8_t usart0_rx_buffer[DMA_BUFFER_SIZE]; // 4字节对齐
__attribute__((aligned(4))) uint8_t usart1_rx_buffer[DMA_BUFFER_SIZE]; // 4字节对齐

/* DMA状态标志 */
volatile uint16_t usart0_rx_count = 0;
volatile uint16_t usart1_rx_count = 0;
volatile uint8_t usart0_rx_ready = 0;
volatile uint8_t usart1_rx_ready = 0;

/*****************************************************************************
  Func Name    : drv_uart_dma_init
  Date Created : 2024/3/28
  Author       : zhangxin
  Description  : 初始化UART DMA
  Input        : void  
  Return       : void
  Caution      : 根据GD32F30x手册修正DMA通道分配
*****************************************************************************/
void drv_uartx_dma_init(DRV_UART_DMA_CONF_S stDrvUartDmaConf)
{
    dma_parameter_struct dma_init_struct;

    /* 启用DMA时钟 */
    rcu_periph_clock_enable(stDrvUartDmaConf.enRcuDMA);

    dma_deinit(stDrvUartDmaConf.enDMAx, stDrvUartDmaConf.enDmaCHx);  // USART0_RX使用通道4
    dma_struct_para_init(&dma_init_struct);

    dma_init_struct.periph_addr = (uint32_t)&USART_DATA(stDrvUartDmaConf.uiUartx); // 外设地址
    dma_init_struct.memory_addr = stDrvUartDmaConf.uiRxBuffer;   // 内存地址
    dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;       // 传输方向
    dma_init_struct.number = DMA_BUFFER_SIZE;                   // 传输数量
    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;   // 外设地址不递增
    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;    // 内存地址递增
    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;   // 外设数据宽度
    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;       // 内存数据宽度
    dma_init_struct.priority = DMA_PRIORITY_HIGH;               // 优先级
    dma_init(stDrvUartDmaConf.enDMAx, stDrvUartDmaConf.enDmaCHx, &dma_init_struct);

    /* 配置循环模式 */
    dma_circulation_enable(stDrvUartDmaConf.enDMAx, stDrvUartDmaConf.enDmaCHx); // 循环模式
    dma_memory_to_memory_disable(stDrvUartDmaConf.enDMAx, stDrvUartDmaConf.enDmaCHx); // 禁用内存到内存模式

    /* 启用DMA中断 */
    dma_interrupt_enable(stDrvUartDmaConf.enDMAx, stDrvUartDmaConf.enDmaCHx, DMA_INT_FTF);
    dma_interrupt_enable(stDrvUartDmaConf.enDMAx, stDrvUartDmaConf.enDmaCHx, DMA_INT_ERR);

    /* 配置NVIC中断,USART接收中断*/
    nvic_irq_enable(stDrvUartDmaConf.uiNvicIrq, stDrvUartDmaConf.uiPrePriority, stDrvUartDmaConf.uiSubPriority); 
    /* 启用UART DMA接收 */
    usart_dma_receive_config(stDrvUartDmaConf.uiUartx, USART_RECEIVE_DMA_ENABLE);
    /* 启动DMA */
    dma_channel_enable(stDrvUartDmaConf.enDMAx, stDrvUartDmaConf.enDmaCHx);  // USART0接收（通道4）
}


/*****************************************************************************
  Func Name    : drv_uart_dma_init
  Date Created : 2024/3/28
  Author       : zhangxin
  Description  : 初始化UART DMA
  Input        : void  
  Return       : void
  Caution      : 根据GD32F30x手册修正DMA通道分配
*****************************************************************************/
void drv_uart_dma_init(void)
{
    /******************** USART0接收DMA配置 (DMA0通道4) ********************/
    DRV_UART_DMA_CONF_S stDrvUart0DmaConf = {
        .enRcuDMA = RCU_DMA0,
        .enDMAx = DMA0,
        .enDmaCHx = DMA_CH4,
        .uiUartx = USART0,
        .uiRxBuffer = (uint32_t)usart0_rx_buffer,
        .uiNvicIrq = DMA0_Channel4_IRQn,
        .uiPrePriority = 1,
        .uiSubPriority = 0
    };
    drv_uartx_dma_init(stDrvUart0DmaConf);

    /******************** USART1接收DMA配置 (DMA0通道5) ********************/
    DRV_UART_DMA_CONF_S stDrvUart1DmaConf = {
        .enRcuDMA = RCU_DMA0,
        .enDMAx = DMA0,
        .enDmaCHx = DMA_CH5,
        .uiUartx = USART1,
        .uiRxBuffer = (uint32_t)usart1_rx_buffer,
        .uiNvicIrq = DMA0_Channel5_IRQn,
        .uiPrePriority = 0,
        .uiSubPriority = 1
    };
    drv_uartx_dma_init(stDrvUart1DmaConf);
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
    /* 启用GPIO时钟 */
    rcu_periph_clock_enable(stDrvUartConf.enRcuGpio);
    /* 启用USART时钟 */
    rcu_periph_clock_enable(stDrvUartConf.enRcuUart);
    /* 配置USART TX引脚 */
    gpio_init(stDrvUartConf.uiGPIOx, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, stDrvUartConf.uiTxPin);
    /* 配置USART RX引脚 */
    gpio_init(stDrvUartConf.uiGPIOx, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, stDrvUartConf.uiRxPin);
    /* USART配置 */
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
    
    // 初始化DMA转发
    /******************** USART0接收DMA配置 (DMA0通道4) ********************/
    DRV_UART_DMA_CONF_S stDrvUart0DmaConf = {
        .enRcuDMA      = RCU_DMA0,
        .enDMAx        = DMA0,
        .enDmaCHx      = DMA_CH4,
        .uiUartx       = USART0,
        .uiRxBuffer    = (uint32_t)usart0_rx_buffer,
        .uiPrePriority = 1,
        .uiSubPriority = 0
    };
    drv_uartx_dma_init(stDrvUart0DmaConf);

    /******************** USART1接收DMA配置 (DMA0通道5) ********************/
    DRV_UART_DMA_CONF_S stDrvUart1DmaConf = {
        .enRcuDMA      = RCU_DMA0,
        .enDMAx        = DMA0,
        .enDmaCHx      = DMA_CH5,
        .uiUartx       = USART1,
        .uiRxBuffer    = (uint32_t)usart1_rx_buffer,
        .uiPrePriority = 0,
        .uiSubPriority = 1
    };
    drv_uartx_dma_init(stDrvUart1DmaConf);

    return;
}

/*****************************************************************************
  Func Name    : dma_forward_data
  Date Created : 2024/3/28
  Author       : zhangxin
  Description  : 转发DMA接收的数据
  Input        : uint32_t dst_uart,
                 uint8_t* buffer,
                 uint16_t length
  Return       : void
  Caution      : 
*****************************************************************************/
void dma_forward_data(uint32_t dst_uart, uint8_t* buffer, uint16_t length)
{
    if (length == 0) return;
    
    /* 直接使用UART发送数据 */
    for (uint16_t i = 0; i < length; i++) {
        usart_data_transmit(dst_uart, buffer[i]);
        while(RESET == usart_flag_get(dst_uart, USART_FLAG_TBE));
    }
}

/*****************************************************************************
  Func Name    : DMA0_Channel4_IRQHandler
  Date Created : 2024/3/28
  Author       : zhangxin
  Description  : USART0接收DMA中断处理（通道4）
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void DMA0_Channel4_IRQHandler(void)
{
    /* 处理传输完成中断 */
    if (dma_interrupt_flag_get(DMA0, DMA_CH4, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH4, DMA_INT_FLAG_FTF);
        
        /* 标记USART0数据准备好 */
        usart0_rx_ready = 1;
        usart0_rx_count = DMA_BUFFER_SIZE;
    }
    
    /* 处理错误中断 */
    if (dma_interrupt_flag_get(DMA0, DMA_CH4, DMA_INT_FLAG_ERR)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH4, DMA_INT_FLAG_ERR);
        
        /* 错误处理：重置DMA */
        dma_channel_disable(DMA0, DMA_CH4);
        dma_transfer_number_config(DMA0, DMA_CH4, DMA_BUFFER_SIZE);
        dma_channel_enable(DMA0, DMA_CH4);
    }
}

/*****************************************************************************
  Func Name    : DMA0_Channel5_IRQHandler
  Date Created : 2024/3/28
  Author       : zhangxin
  Description  : USART1接收DMA中断处理（通道5）
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void DMA0_Channel5_IRQHandler(void)
{
    /* 处理传输完成中断 */
    if (dma_interrupt_flag_get(DMA0, DMA_CH5, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH5, DMA_INT_FLAG_FTF);
        
        /* 标记USART1数据准备好 */
        usart1_rx_ready = 1;
        usart1_rx_count = DMA_BUFFER_SIZE;
    }
    
    /* 处理错误中断 */
    if (dma_interrupt_flag_get(DMA0, DMA_CH5, DMA_INT_FLAG_ERR)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH5, DMA_INT_FLAG_ERR);
        
        /* 错误处理：重置DMA */
        dma_channel_disable(DMA0, DMA_CH5);
        dma_transfer_number_config(DMA0, DMA_CH5, DMA_BUFFER_SIZE);
        dma_channel_enable(DMA0, DMA_CH5);
    }
}

/*****************************************************************************
  Func Name    : drv_uart_manage
  Date Created : 2024/3/28
  Author       : zhangxin
  Description  : UART数据管理（主循环处理）
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void drv_uart_manage(void)
{
    /* 处理USART0接收到的数据 */
    if (usart0_rx_ready) {
        // 转发USART0数据到USART1
        dma_forward_data(USART1, usart0_rx_buffer, usart0_rx_count);
        
        // 重置标志
        usart0_rx_ready = 0;
        usart0_rx_count = 0;
    }
    
    /* 处理USART1接收到的数据 */
    if (usart1_rx_ready) {
        // 转发USART1数据到USART0
        dma_forward_data(USART0, usart1_rx_buffer, usart1_rx_count);
        
        // 重置标志
        usart1_rx_ready = 0;
        usart1_rx_count = 0;
    }
}


