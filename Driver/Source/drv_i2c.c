/***********************************************
* Copyright 2024, All right reserved
************************************************/
/**
*@file   drv_i2c.c
*@brief  I2C驱动程序
*@author z00800
*@date   2023/6/20
*@see    https://www.doxygen.nl/index.html
*/

#include "common.h"

volatile ErrStatus      status;
volatile uint8_t       *i2c_rxbuffer;
uint8_t i2c_buffer_receiver[16];

/**
* @brief  I2Cx初始化
* @param[in] DRV_I2C_CONF_S stDrvI2cConf    I2C配置
* @return OPT_RET
* @retval
*/
static void drv_i2cx_init (DRV_I2C_CONF_S stDrvI2cConf)
{
    rcu_periph_clock_enable(stDrvI2cConf.enRcuGpio);
    rcu_periph_clock_enable(stDrvI2cConf.enRcuI2c);
    gpio_init(stDrvI2cConf.uiGPIOx, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ, stDrvI2cConf.uiSclPin);
    gpio_init(stDrvI2cConf.uiGPIOx, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ, stDrvI2cConf.uiSdaPin);

    /* configure I2C clock */
    i2c_clock_config(stDrvI2cConf.uiI2Cx, stDrvI2cConf.uiClkSpeed, I2C_DTCY_2);
    /* configure I2C address */
    i2c_mode_addr_config(stDrvI2cConf.uiI2Cx, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, stDrvI2cConf.uiI2cAddr);
    /* enable I2C0 */
    i2c_enable(stDrvI2cConf.uiI2Cx);
    /* enable acknowledge */
    i2c_ack_config(stDrvI2cConf.uiI2Cx, I2C_ACK_ENABLE);
}

/**
* @brief  I2C0初始化
* @param[in] none    命令行环境变量
* @return none
* @retval
*/
void drv_i2c0_init (void)
{
    DRV_I2C_CONF_S astDrvI2cConf = {RCU_GPIOB, RCU_I2C0, GPIOB, GPIO_PIN_6, 
                                    GPIO_PIN_7, I2C0, 100000, 0x72};
    drv_i2cx_init (astDrvI2cConf);
}

/**
* @brief  I2C1初始化
* @param[in] none
* @return none
* @retval
*/
void drv_i2c1_init (void)
{
    DRV_I2C_CONF_S astDrvI2cConf = {RCU_GPIOB, RCU_I2C1, GPIOB, GPIO_PIN_8, 
                                    GPIO_PIN_9, I2C1, 100000, 0xA0};
    drv_i2cx_init (astDrvI2cConf);
    nvic_priority_group_set(NVIC_PRIGROUP_PRE1_SUB3);
    nvic_irq_enable(I2C1_EV_IRQn, 0, 4);
    nvic_irq_enable(I2C1_ER_IRQn, 0, 1);
    /* enable the I2C0 interrupt */
    i2c_interrupt_enable(I2C1, I2C_INT_ERR);
    i2c_interrupt_enable(I2C1, I2C_INT_BUF);
    i2c_interrupt_enable(I2C1, I2C_INT_EV);
    i2c_rxbuffer = i2c_buffer_receiver;
    status = ERROR;
}

/**
* @brief  I2C初始化
* @param[in] none 
* @return none
* @retval
*/
void drv_i2c_init (void)
{
   drv_i2c0_init();
   drv_i2c1_init();
}

/**
* @brief  I2C1写设备
* @param[in] uint8_t slave_address    从设备地址
* @param[in] uint8_t *pdata           数据
* @param[in] uint8_t bytes            字节长度
* @param[in] uint8_t reg              寄存器地址
* @return none
* @retval
*/
void i2c0_master_write (uint8_t slave_address, uint8_t *pdata, uint8_t bytes, uint8_t reg)
{
    uint8_t  i;

    //i2c_ackpos_config(I2C0, I2C_ACKPOS_NEXT);
    /* wait until I2C bus is idle */
    while (i2c_flag_get (I2C0, I2C_FLAG_I2CBSY));
    /* send a start condition to I2C bus */
    i2c_start_on_bus (I2C0);
    /* wait until SBSEND bit is set */
    while (!i2c_flag_get (I2C0, I2C_FLAG_SBSEND));
    /* send slave address to I2C bus */
    i2c_master_addressing (I2C0, slave_address, I2C_TRANSMITTER);
    /* wait until ADDSEND bit is set */
    while (!i2c_flag_get (I2C0, I2C_FLAG_ADDSEND));
    /* clear ADDSEND bit */
    //gpio_bit_set(GPIOB, GPIO_PIN_0);
    i2c_flag_clear (I2C0, I2C_FLAG_ADDSEND);
    /* wait until the transmit data buffer is empty */
    while (!i2c_flag_get (I2C0, I2C_FLAG_TBE))
        ;
    /* data transmission */
    i2c_data_transmit (I2C0, reg); // transmission  reg
    /* wait until the TBE bit is set */
    while (!i2c_flag_get (I2C0, I2C_FLAG_TBE))
        ;
    for (i = 0; i < bytes; i++)
    {
        /* data transmission */
        i2c_data_transmit (I2C0, pdata[i]); //MSB fisrt
        /* wait until the TBE bit is set */
        while (!i2c_flag_get (I2C0, I2C_FLAG_TBE));
        //printf ("\n\r write slaver [0x%x] is 0x%x:\n\r", i + reg, pdata[i]);
    }
    /* send a stop condition to I2C bus */
    i2c_stop_on_bus (I2C0);
    /* wait until stop condition generate */
    while (I2C_CTL1 (I2C0) & 0x0200);
}

/**
* @brief  I2C1读设备
* @param[in] uint8_t slave_address    从设备地址
* @param[in] uint8_t *pdata           数据
* @param[in] uint8_t bytes            字节长度
* @return none
* @retval
*/
void i2c0_read (uint8_t slave_address, uint8_t *pdata, uint8_t bytes)
{
    uint8_t  i;
    /* send a NACK for the next data byte which will be received into the shift register */
    i2c_ackpos_config (I2C0, I2C_ACKPOS_NEXT);
    /* wait until I2C bus is idle */
    while (i2c_flag_get (I2C0, I2C_FLAG_I2CBSY));
    /* send a start condition to I2C bus */
    i2c_start_on_bus (I2C0);
    /* wait until SBSEND bit is set */
    while (!i2c_flag_get (I2C0, I2C_FLAG_SBSEND));
    i2c_master_addressing (I2C0, slave_address, I2C_RECEIVER);
    /* wait until ADDSEND bit is set */
    while (!i2c_flag_get (I2C0, I2C_FLAG_ADDSEND));
    /* clear ADDSEND bit */
    i2c_flag_clear (I2C0, I2C_FLAG_ADDSEND);
    /* Wait until the last data byte is received into the shift register */
    while (!i2c_flag_get (I2C0, I2C_FLAG_BTC));
    /* wait until the RBNE bit is set */
    //while(!i2c_flag_get(I2C0, I2C_FLAG_RBNE))
    // ;
    i2c_ack_config (I2C0, I2C_ACK_DISABLE);
    for (i = 0; i < bytes; i++)
    {
        /* wait until the RBNE bit is set */
        while (!i2c_flag_get (I2C0, I2C_FLAG_RBNE))
            ;
        /* read a data from I2C_DATA */
        pdata[i] = i2c_data_receive (I2C0);
    }
    /* send a stop condition to I2C bus */
    i2c_stop_on_bus (I2C0);
    /* wait until stop condition generate */
    while (I2C_CTL1 (I2C0) & 0x0200);
}

/*!
    \brief      handle I2C1 event interrupt request
    \param[in]  none
    \param[out] none
    \retval     none
*/
void I2C1_EV_IRQHandler(void)
{
    if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_ADDSEND)) {
        /* clear the ADDSEND bit */
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_ADDSEND);
    } else if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_RBNE)) {
        /* if reception data register is not empty ,I2C1 will read a data from I2C_DATA */
        *i2c_rxbuffer++ = i2c_data_receive(I2C1);
    } else if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_STPDET)) {
        /* 接收完成，可以设置处理电源开关 */
        status = SUCCESS;
        /* clear the STPDET bit */
        i2c_enable(I2C1);
    }
}

/*!
    \brief      handle I2C1 error interrupt request
    \param[in]  none
    \param[out] none
    \retval     none
*/
void I2C1_ER_IRQHandler(void)
{
    /* no acknowledge received */
    if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_AERR)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_AERR);
    }

    /* SMBus alert */
    if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_SMBALT)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_SMBALT);
    }

    /* bus timeout in SMBus mode */
    if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_SMBTO)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_SMBTO);
    }

    /* over-run or under-run when SCL stretch is disabled */
    if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_OUERR)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_OUERR);
    }

    /* arbitration lost */
    if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_LOSTARB)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_LOSTARB);
    }

    /* bus error */
    if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_BERR)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_BERR);
    }

    /* CRC value doesn't match */
    if(i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_PECERR)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_PECERR);
    }
    /* disable the error interrupt */
    i2c_interrupt_disable(I2C1, I2C_INT_ERR);
    i2c_interrupt_disable(I2C1, I2C_INT_BUF);
    i2c_interrupt_disable(I2C1, I2C_INT_EV);
}



