/***********************************************
* Copyright 2024, All right reserved
************************************************/
/**
*@file   drv_led.c
*@brief  点灯流程
*@author z00800
*@date   2023/6/20
*/

#include "common.h"

DRV_LED_CONF_S g_stDrvLedConf = {
        GPIO_GBE_LED_LINK, 
        PIN__GBE_LED_LINK, 
        GPIO_GBE_LED_ACT, 
        PIN__GBE_LED_ACT, 
        GPIO_ETH0_LED, 
        PIN__ETH0_LED
};

DRV_LED_CONF_S g_stDrvLed1Conf = {
        GPIO_GBE1_LED_LINK, 
        PIN__GBE1_LED_LINK, 
        GPIO_GBE1_LED_ACT, 
        PIN__GBE1_LED_ACT, 
        GPIO_ETH1_LED, 
        PIN__ETH1_LED
};

/*!
    \brief      drv_led_init
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_led_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);
    rcu_periph_clock_enable(RCU_AF);
    /* SWD remap */
    //gpio_pin_remap_config(GPIO_SWJ_SWDPENABLE_REMAP, ENABLE);
    /* gpio init */
    gpio_init(g_stDrvLedConf.uiGpioLedLink, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, g_stDrvLedConf.uiPinLedLink);
    gpio_init(g_stDrvLedConf.uiGpioLedAct, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, g_stDrvLedConf.uiPinLedAct);
    gpio_init(g_stDrvLed1Conf.uiGpioLedLink, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, g_stDrvLed1Conf.uiPinLedLink);
    gpio_init(g_stDrvLed1Conf.uiGpioLedAct, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, g_stDrvLed1Conf.uiPinLedAct);
    gpio_init(g_stDrvLedConf.uiGpioEthLed, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, g_stDrvLedConf.uiPinEthLed);
    gpio_init(g_stDrvLed1Conf.uiGpioEthLed, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, g_stDrvLed1Conf.uiPinEthLed);
    gpio_bit_set(g_stDrvLedConf.uiGpioEthLed, g_stDrvLedConf.uiPinEthLed);
    gpio_bit_set(g_stDrvLed1Conf.uiGpioEthLed, g_stDrvLed1Conf.uiPinEthLed);
}

/*!
    \brief      monitor_ledx
    \param[in]  none
    \param[out] none
    \retval     none
*/
void monitor_led(DRV_LED_CONF_S stDrvLedConf)
{
    if (RESET == gpio_input_bit_get(stDrvLedConf.uiGpioLedLink, stDrvLedConf.uiPinLedLink)) 
    {
        if (RESET == gpio_input_bit_get(stDrvLedConf.uiGpioLedAct, stDrvLedConf.uiPinLedAct))
        {
            gpio_bit_reset(stDrvLedConf.uiGpioEthLed, stDrvLedConf.uiPinEthLed);
        }
        else
        {
            gpio_bit_set(stDrvLedConf.uiGpioEthLed, stDrvLedConf.uiPinEthLed);
        }
    }
    else
    {
        gpio_bit_set(stDrvLedConf.uiGpioEthLed, stDrvLedConf.uiPinEthLed);
    }
}

/*!
    \brief      monitor_ledx
    \param[in]  none
    \param[out] none
    \retval     none
*/
void monitor_led1(DRV_LED_CONF_S stDrvLedConf)
{
    if (SET == gpio_input_bit_get(stDrvLedConf.uiGpioLedLink, stDrvLedConf.uiPinLedLink)) 
    {
        if (RESET == gpio_input_bit_get(stDrvLedConf.uiGpioLedAct, stDrvLedConf.uiPinLedAct))
        {
            gpio_bit_reset(stDrvLedConf.uiGpioEthLed, stDrvLedConf.uiPinEthLed);
        }
        else
        {
            gpio_bit_set(stDrvLedConf.uiGpioEthLed, stDrvLedConf.uiPinEthLed);
        }
    }
    else
    {
        gpio_bit_set(stDrvLedConf.uiGpioEthLed, stDrvLedConf.uiPinEthLed);
    }
}


/*!
    \brief      monitor_led
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_monitor_led(void)
{
    monitor_led(g_stDrvLedConf);
    monitor_led1(g_stDrvLed1Conf);
}


