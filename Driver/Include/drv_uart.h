/******************************************************************************
        Copyright (C), 20240130, yunjian.
 ------------------------------------------------------------------------------
 File Name     : uart.h
 Author        : zhangxin
 Date Created  : 2024/2/21
 Description   : 调试串口头文件
   
 ------------------------------------------------------------------------------
 Modification History:
 DATE         NAME            DESCRIPTION
 2024/2/21     zhangxin       add new
 ------------------------------------------------------------------------------
******************************************************************************/
#ifndef _UART_H
#define _UART_H

#define USART_BUFF_MAX 80

typedef struct tagDRV_UART_CONF
{
    rcu_periph_enum enRcuGpio;
    rcu_periph_enum enRcuUart;
    uint32_t uiGPIOx;
	uint32_t uiTxPin;
    uint32_t uiRxPin;
    uint32_t uiUartx;
	uint32_t uiBaudval;
}DRV_UART_CONF_S;

/*****************************************************************************
  Func Name    : drv_uart_manage
  Date Created : 2024/2/21
  Author       : zhangxin
  Description  : 命令行管理
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void drv_uart_manage (void);

/*****************************************************************************
  Func Name    : drv_uart_init
  Date Created : 2024/2/26
  Author       : zhangxin
  Description  : UART初始化
  Input        : void  
  Return       : void
  Caution      : 
*****************************************************************************/
void drv_uart_init(void);
#endif

