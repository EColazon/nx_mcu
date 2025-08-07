/***********************************************
* Copyright 2024, All right reserved
************************************************/
/**
*@file   drv_wdi.c
*@brief  喂狗流程
*@author z00800
*@date   2023/6/20
*/

#include "common.h"

/*!
    \brief      drv_wdi_init
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_wdi_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_AF);
    /* SWD remap */
    //gpio_pin_remap_config(GPIO_SWJ_SWDPENABLE_REMAP, ENABLE);
    /* gpio init */
    gpio_init(GPIO_WDI, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, PIN__WDI);
    gpio_bit_set(GPIO_WDI, PIN__WDI);
}


/*!
    \brief      drv_feed_wdi
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_feed_wdi(void)
{
    if (RESET == gpio_input_bit_get(GPIO_WDI, PIN__WDI)){
        gpio_bit_set(GPIO_WDI, PIN__WDI);
    }else{
        gpio_bit_reset(GPIO_WDI, PIN__WDI);
    }
}


