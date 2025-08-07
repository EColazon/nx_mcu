/***********************************************
* Copyright 2024, All right reserved
************************************************/
/**
*@file   drv_power.h
*@brief  上下电流程
*@author z00800
*@date   2023/6/20
*@see    https://www.doxygen.nl/index.html
*/

#ifndef DRV_POWER_H
#define DRV_POWER_H

#define GPIO_MOD_ID          GPIOA
#define PIN__MOD_ID          GPIO_PIN_7
#define GPIO_VIN_LPWR_ON     GPIOC
#define PIN__VIN_LPWR_ON     GPIO_PIN_14
#define GPIO_VIN_PWR_ON      GPIOC
#define PIN__VIN_PWR_ON      GPIO_PIN_4   
#define GPIO_FORCE_OFF       GPIOA
#define PIN__FORCE_OFF       GPIO_PIN_11   
#define GPIO_BMCU_POWER_EN   GPIOA
#define PIN__BMCU_POWER_EN   GPIO_PIN_15
#define GPIO_SYS_RESET_H     GPIOA
#define PIN__SYS_RESET_H     GPIO_PIN_8
#define GPIO_PWR_1V8_EN      GPIOB
#define PIN__PWR_1V8_EN      GPIO_PIN_13
#define GPIO_P3V3_EN         GPIOA
#define PIN__P3V3_EN         GPIO_PIN_12
#define GPIO_PWR_DISCHRG     GPIOC
#define PIN__PWR_DISCHRG     GPIO_PIN_5
#define GPIO_BMCU_PWR_BTN_N  GPIOB
#define PIN__BMCU_PWR_BTN_N  GPIO_PIN_3

// 状态定义
typedef enum {
    STATE_IDLE = 0,
    STATE_POWER_UP_MONITOR,
    STATE_POWER_DOWN_MONITOR
} power_state_t;


/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_power_init(void);

/*!
    \brief      电源状态机处理函数
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_power_state_machine(void);
int adc_software_check(void);
#endif /* DRV_POWER_H */

