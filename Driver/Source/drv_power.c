/***********************************************
* Copyright 2024, All right reserved
************************************************/
/**
*@file   drv_power.c
*@brief  上下电流程
*@author z00800
*@date   2023/6/20
*/

#include "common.h"

/*!
    \brief      drv_reset_init function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_reset_init(void)
{
    // RESET_H设置为输入
    gpio_init(GPIO_SYS_RESET_H, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, PIN__SYS_RESET_H);
    // 其余电压设置为输出
    gpio_init(GPIO_PWR_1V8_EN, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, PIN__PWR_1V8_EN);
    gpio_init(GPIO_P3V3_EN, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, PIN__P3V3_EN);
    gpio_init(GPIO_PWR_DISCHRG, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, PIN__PWR_DISCHRG);
    gpio_bit_reset(GPIO_PWR_1V8_EN, PIN__PWR_1V8_EN);
    gpio_bit_reset(GPIO_P3V3_EN, PIN__P3V3_EN);
    // 连接EXTI8到GPIOA
    gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOA, GPIO_PIN_SOURCE_8);
    // 配置EXTI8为双边沿触发
    exti_init(EXTI_8, EXTI_INTERRUPT, EXTI_TRIG_BOTH);
    // 清除中断挂起标志
    exti_interrupt_flag_clear(EXTI_8);
    // 配置NVIC
    nvic_irq_enable(EXTI5_9_IRQn, 2, 0);
}

volatile uint8_t last_edge = 0; // 0=上升沿, 1=下降沿

void EXTI5_9_IRQHandler(void)
{
    /* 检查EXTI8中断标志 */
    if (exti_interrupt_flag_get(EXTI_8) != RESET) {
        delay_1ms(1); //简单延时防抖
        if (RESET == gpio_input_bit_get(GPIO_SYS_RESET_H, PIN__SYS_RESET_H)) {
            // RESET变为低电平（下降沿）：SET其余电压
            last_edge = 1; // 记录下降沿
            gpio_bit_set(GPIO_PWR_1V8_EN, PIN__PWR_1V8_EN);
            gpio_bit_set(GPIO_P3V3_EN, PIN__P3V3_EN);
        } else {
            // RESET变为高电平（上升沿）：RESET其余电压
            last_edge = 0; // 记录上升沿
            gpio_bit_reset(GPIO_PWR_1V8_EN, PIN__PWR_1V8_EN);
            gpio_bit_reset(GPIO_P3V3_EN, PIN__P3V3_EN);
            gpio_bit_set(GPIO_PWR_DISCHRG, PIN__PWR_DISCHRG);
        }
        /* 清除中断标志 */
        exti_interrupt_flag_clear(EXTI_8);
    }
}

/*!
    \brief      drv_power_init function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_power_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_AF);
    /* SWD remap */
    gpio_pin_remap_config(GPIO_SWJ_SWDPENABLE_REMAP, ENABLE);
    /* gpio init */
    gpio_init(GPIO_MOD_ID, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, PIN__MOD_ID);
    gpio_init(GPIO_FORCE_OFF, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, PIN__FORCE_OFF);

    gpio_init(GPIO_VIN_LPWR_ON, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, PIN__VIN_LPWR_ON);
    gpio_init(GPIO_VIN_PWR_ON, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, PIN__VIN_PWR_ON);
    gpio_init(GPIO_BMCU_POWER_EN, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, PIN__BMCU_POWER_EN);
	gpio_bit_reset(GPIO_VIN_LPWR_ON, PIN__VIN_LPWR_ON);
	gpio_bit_reset(GPIO_VIN_PWR_ON, PIN__VIN_PWR_ON);
    drv_reset_init();
    delay_1ms(200);
    if (SET == gpio_input_bit_get(GPIO_MOD_ID, PIN__MOD_ID)){
        gpio_bit_reset(GPIO_VIN_LPWR_ON, PIN__VIN_LPWR_ON);
        gpio_bit_set(GPIO_VIN_PWR_ON, PIN__VIN_PWR_ON);
    }else{
        gpio_bit_reset(GPIO_VIN_PWR_ON, PIN__VIN_PWR_ON);
        gpio_bit_set(GPIO_VIN_LPWR_ON, PIN__VIN_LPWR_ON);
    }
}

/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void process_power_up(void)
{
    /* power up */
    gpio_bit_set(GPIO_BMCU_POWER_EN, PIN__BMCU_POWER_EN);
    delay_1ms(10);
}

/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void process_power_down(void)
{
    gpio_bit_reset(GPIO_BMCU_POWER_EN, PIN__BMCU_POWER_EN);
    delay_1ms(1);
    gpio_bit_reset(GPIO_VIN_LPWR_ON, PIN__VIN_LPWR_ON);
    gpio_bit_reset(GPIO_VIN_PWR_ON, PIN__VIN_PWR_ON);
}


/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void process_power_down_by_vddin(void)
{
     /* 关闭其余电压，并使能泄放信号 */
    gpio_bit_reset(GPIO_PWR_1V8_EN, PIN__PWR_1V8_EN);
    gpio_bit_reset(GPIO_P3V3_EN, PIN__P3V3_EN);
    gpio_bit_set(GPIO_PWR_DISCHRG, PIN__PWR_DISCHRG);
    delay_1ms(5);
    gpio_bit_reset(GPIO_BMCU_POWER_EN, PIN__BMCU_POWER_EN);
   // gpio_bit_set(GPIO_SYS_RESET_H, PIN__SYS_RESET_H);
    delay_1ms(1);
   
    gpio_bit_reset(GPIO_VIN_LPWR_ON, PIN__VIN_LPWR_ON);
    gpio_bit_reset(GPIO_VIN_PWR_ON, PIN__VIN_PWR_ON);
}

static volatile power_state_t g_power_state = STATE_IDLE;
static volatile uint8_t g_force_off = 1;

/*!
    \brief      check_force_off_low function
    \param[in]  none
    \param[out] none
    \retval     none
*/
static uint8_t check_force_off_low(void)
{
    return (RESET == gpio_input_bit_get(GPIO_FORCE_OFF, PIN__FORCE_OFF));
}

/*!
    \brief      电源状态机处理函数
    \param[in]  none
    \param[out] none
    \retval     none
*/
void drv_power_state_machine(void)
{
    switch (g_power_state) {
        case STATE_IDLE:
            // 检测低电平触发上电序列
            if (check_force_off_low()) {
                if (g_force_off == 1) {
                    g_force_off = 0;
                    set_count(400); // 设置计时
                    g_power_state = STATE_POWER_UP_MONITOR;
                }
            } 
            // 检测高电平触发下电序列
            else {
                if (g_force_off == 0) {
                    g_force_off = 1;
                    set_count(50); // 设置计时
                    g_power_state = STATE_POWER_DOWN_MONITOR;
                }
            }
            break;
            
        case STATE_POWER_UP_MONITOR:
            // 在400ms内检测到高电平则取消上电
            if (!check_force_off_low()) {
                g_force_off = 1;
                g_power_state = STATE_IDLE;
                set_count(0); // 主动结束计时
            }
            // 延时结束执行上电操作
            else if (get_count() == 0) {
                process_power_up();
                g_power_state = STATE_IDLE;
            }
            break;
            
        case STATE_POWER_DOWN_MONITOR:
            // 在50ms内检测到低电平则取消下电
            if (check_force_off_low()) {
                g_force_off = 0;
                g_power_state = STATE_IDLE;
                set_count(0); // 主动结束计时
            }
            // 延时结束执行下电操作
            else if (get_count() == 0) {
                process_power_down();
                g_power_state = STATE_IDLE;
            }
            break;
            
        default:
            // 错误处理
            g_power_state = STATE_IDLE;
            break;
    }
}



int adc_software_check(void)
{
    float vref_value;
    uint16_t code = 0;
    
    /* ADC software trigger enable */
    adc_software_trigger_enable(ADC0, ADC_INSERTED_CHANNEL);
    
    /* delay a time in milliseconds */
    delay_1ms(1);

    code = ADC_IDATA0(ADC0);

    vref_value = (code * 3.3f / 4096.0f * 6.0f);
    if (vref_value < 10.5f)
        process_power_down_by_vddin();

    return code;
}


