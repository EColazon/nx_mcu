/***********************************************
* Copyright 2024, All right reserved
************************************************/
/**
*@file   drv_led.h
*@brief  上下电流程
*@author z00800
*@date   2023/6/20
*@see    https://www.doxygen.nl/index.html
*/

#ifndef DRV_LED_H
#define DRV_LED_H

#define GPIO_ETH0_LED        GPIOC
#define PIN__ETH0_LED        GPIO_PIN_11
#define GPIO_ETH1_LED        GPIOD
#define PIN__ETH1_LED        GPIO_PIN_2

#define GPIO_GBE_LED_LINK    GPIOA
#define PIN__GBE_LED_LINK    GPIO_PIN_6
#define GPIO_GBE_LED_ACT     GPIOA
#define PIN__GBE_LED_ACT     GPIO_PIN_5

#define GPIO_GBE1_LED_LINK   GPIOA
#define PIN__GBE1_LED_LINK   GPIO_PIN_4
#define GPIO_GBE1_LED_ACT    GPIOA
#define PIN__GBE1_LED_ACT    GPIO_PIN_1

typedef struct tagDRV_LED_CONF
{
    uint32_t uiGpioLedLink;
    uint32_t uiPinLedLink;
    uint32_t uiGpioLedAct;
	uint32_t uiPinLedAct;
    uint32_t uiGpioEthLed;
    uint32_t uiPinEthLed;
}DRV_LED_CONF_S;

/*!
    \brief      drv_led_init
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_led_init(void);

/*!
    \brief      monitor_led
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_monitor_led(void);
#endif /* DRV_LED_H */


