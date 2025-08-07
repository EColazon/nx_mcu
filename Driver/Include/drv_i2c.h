/***********************************************
* Copyright 2024, All right reserved
************************************************/
/**
*@file   drv_i2c.h
*@brief  I2C驱动程序头文件
*@author z00800
*@date   2023/6/20
*@see    https://www.doxygen.nl/index.html
*/

#ifndef DRV_I2C_H
#define DRV_I2C_H

typedef struct tagDRV_I2C_CONF
{
    rcu_periph_enum enRcuGpio;
    rcu_periph_enum enRcuI2c;
    uint32_t uiGPIOx;
	uint32_t uiSclPin;
    uint32_t uiSdaPin;
    uint32_t uiI2Cx;
	uint32_t uiClkSpeed;
    uint32_t uiI2cAddr;
}DRV_I2C_CONF_S;


/**
* @brief  I2Cx初始化
* @param[in] DRV_I2C_CONF_S stDrvI2cConf    I2C配置
* @return OPT_RET
* @retval
*/
static void drv_i2cx_init (DRV_I2C_CONF_S stDrvI2cConf);

/**
* @brief  I2C0初始化
* @param[in] none
* @return none
* @retval
*/
void drv_i2c0_init (void);

/**
* @brief  I2C1初始化
* @param[in] none
* @return none
* @retval
*/
void drv_i2c1_init (void);

/**
* @brief  I2C初始化
* @param[in] none 
* @return none
* @retval
*/
void drv_i2c_init (void);

/**
* @brief  I2C1写设备
* @param[in] uint8_t slave_address    从设备地址
* @param[in] uint8_t *pdata           数据
* @param[in] uint8_t bytes            字节长度
* @param[in] uint8_t reg              寄存器地址
* @return none
* @retval
*/
void i2c0_master_write (uint8_t slave_address, uint8_t *pdata, uint8_t bytes, uint8_t reg);

/**
* @brief  I2C1读设备
* @param[in] uint8_t slave_address    从设备地址
* @param[in] uint8_t *pdata           数据
* @param[in] uint8_t bytes            字节长度
* @return none
* @retval
*/
void i2c0_read (uint8_t slave_address, uint8_t *pdata, uint8_t bytes);
#endif /* DRV_I2C_H */


