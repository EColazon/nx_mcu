/******************************************************************************
        Copyright (C), 20240130, yunjian.
 ------------------------------------------------------------------------------
 File Name     : common.h
 Author        : zhangxin
 Date Created  : 2024/2/21
 Description   : 通用头文件
   
 ------------------------------------------------------------------------------
 Modification History:
 DATE         NAME            DESCRIPTION
 2024/2/21     zhangxin       add new
 ------------------------------------------------------------------------------
******************************************************************************/

#ifndef _COMMON_H
#define _COMMON_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>

#define IIC_ADDR_PCA9545_U179   0xE0
#define IIC_ADDR_PCA9545_U181   0xE2
#define IIC_ADDR_PCA9545_U184   0xE4
#define IIC_ADDR_PCA9545_U180   0xE0
#define IIC_ADDR_PCA9545_U182   0xE2
#define IIC_ADDR_PCA9545_U183   0xE4
#define IIC_ADDR_PCA9545_U188   0xE0
#define IIC_ADDR_PCA9545_U189   0xE2

#define IIC_ADDR_INA226         0x80

#define CPU_IIC_0 0
#define CPU_IIC_1 1
#define CPU_IIC_2 2

#define SOFTWAREVERSION 100

/* CPLD 寄存器地址 */
#define REG_LOGIC_VESION    0x2b    /* 逻辑版本查询寄存器 */
#define REG_PCB_VESION      0x2a    /* PCB版本查询寄存器 */

#define I2C_FAN_VERSION_ADDRESS   0x00       /* 风扇版本存放地址 */ 
#define I2C_FAN_VERSION_MAX_SIZE  12         /* 风扇版本长度 */ 

/* 基础函数 */
#include "basetype.h"
#include "circular_queue.h"
#include "error_code.h"
#include "string.h"
/* 官方库函数以及时钟函数 */
#include "gd32f30x.h"
#include "core_cm4.h"   // CMSIS Cortex-M4核心头文件
#include "core_cmInstr.h"
#include "gd32f30x_it.h"
#include "gd32f30x_libopt.h"
#include "systick.h"
/* 命令行函数 */
#include "nr_micro_shell.h"
#include "nr_micro_shell_config.h"
/* 驱动函数 */
#include "drv_i2c.h"
#include "drv_power.h"
#include "drv_uart.h"
//#include "drv_uart_dma.h"
#include "drv_led.h"
#include "drv_wdi.h"
/* 应用函数 */
#include "user_shell.h"
#endif

