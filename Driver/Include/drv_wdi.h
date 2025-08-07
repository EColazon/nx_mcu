/***********************************************
* Copyright 2024, All right reserved
************************************************/
/**
*@file   drv_wdi.h
*@brief  喂狗流程
*@author z00800
*@date   2023/6/20
*@see    https://www.doxygen.nl/index.html
*/

#ifndef DRV_WDI_H
#define DRV_WDI_H

#define GPIO_WDI        GPIOB
#define PIN__WDI        GPIO_PIN_1

/*!
    \brief      drv_wdi_init
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_wdi_init(void);

/*!
    \brief      drv_feed_wdi
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_feed_wdi(void);
#endif /* DRV_WDI_H */



