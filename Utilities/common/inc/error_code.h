/**
 * @file error_code.h
 * @author mengxiangjuan
 * @brief
 * @version 1.0
 * @date 2023-06-16
 * @copyright
 *
 */
#ifndef __ERROR_CODE_H__
#define __ERROR_CODE_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef int OPERATE_RET;

/****************************************************************************
       the error code marco define for module GLOBAL
****************************************************************************/
#define OPRT_OK                                            (-0x0000)  //0, 执行成功
#define OPRT_COM_ERROR                                     (-0x0001)  //-1, 通用错误
#define OPRT_INVALID_PARM                                  (-0x0002)  //-2, 无效的入参
#define OPRT_MALLOC_FAILED                                 (-0x0003)  //-3, 内存分配失败
#define OPRT_NOT_SUPPORTED                                 (-0x0004)  //-4, 不支持
#define OPRT_NOT_FOUND                                     (-0x0006)  //-6, 没有找到对象
#define OPRT_CR_CJSON_ERR                                  (-0x0007)  //-7, 创建json对象失败
#define OPRT_CJSON_PARSE_ERR                               (-0x0008)  //-8, json解析失败
#define OPRT_CJSON_GET_ERR                                 (-0x0009)  //-9, 获取json对象失败
#define OPRT_CR_MUTEX_ERR                                  (-0x000a)  //-10, 创建信号量失败
#define OPRT_CRC_FAILED                                    (-0x0013)  //-19, CRC校验失败
#define OPRT_TIMEOUT                                       (-0x0014)  //-20, 超时
#define OPRT_INIT_MORE_THAN_ONCE                           (-0x0015)  //-21, 初始化超过一次
#define OPRT_INDEX_OUT_OF_BOUND                            (-0x0016)  //-22, 索引越界
#define OPRT_RESOURCE_NOT_READY                            (-0x0017)  //-23, 资源未完善
#define OPRT_EXCEED_UPPER_LIMIT                            (-0x0018)  //-24, 超过上限
#define OPRT_NOT_EXIST                                     (-0x001e)  //-30, 不存在
#define OPRT_VERSION_FMT_ERR                               (-0x0024)  //-36, 版本不匹配
#define OPRT_GLOBAL_ERRCODE_MAX_CNT 37


/****************************************************************************
        the error code marco define for module UTILITIES
****************************************************************************/
#define OPRT_UTILITIES_PARTITION_EMPTY                (-0x0200)  //-512, 无空闲链表
#define OPRT_UTILITIES_PARTITION_FULL                 (-0x0201)  //-513, 链表已满
#define OPRT_UTILITIES_PARTITION_NOT_FOUND            (-0x0202)  //-514, 链表未遍历到
#define OPRT__UTILITIES_ERRCODE_MAX_CNT 3


/****************************************************************************
        the error code marco define for module TIMEQ
****************************************************************************/
#define OPRT_TIMERID_EXIST                            (-0x0600)  //-1536, 定时器ID已存在
#define OPRT_TIMERID_NOT_FOUND                        (-0x0601)  //-1537, 未找到指定定时器ID
#define OPRT_TIMEQ_TIMERID_UNVALID                    (-0x0602)  //-1538, 定时器ID非法
#define OPRT_TIMEQ_GET_IDLE_TIMERID_ERROR             (-0x0603)  //-1539, 获取空闲定时器ID错误
#define OPRT_TIMEQ_ERRCODE_MAX_CNT 4


/****************************************************************************
        the error code marco define for module EVENT
****************************************************************************/
#define OPRT_EVENT_INVALID_EVENT_NAME                 (-0x0f00)  //-3840, 无效的事件名
#define OPRT_EVENT_INVALID_EVENT_DESC                 (-0x0f01)  //-3841, 无效的事件描述
#define OPRT_EVENT_ERRCODE_MAX_CNT 2



/****************************************************************************
            the error code marco define for module MUTEX
****************************************************************************/
#define OPRT_MUTEX_CREAT_FAILED                 (-0x6500)  //-25856, 创建失败
#define OPRT_MUTEX_LOCK_FAILED                  (-0x6501)  //-25857, lock失败
#define OPRT_MUTEX_UNLOCK_FAILED                (-0x6502)  //-25858, unlock失败
#define OPRT_MUTEX_RELEASE_FAILED               (-0x6503)  //-25859, 释放失败
#define OPRT_MUTEX_ERRCODE_MAX_CNT 4


/****************************************************************************
            the error code marco define for module SEM
****************************************************************************/
#define OPRT_SEM_CREAT_FAILED                   (-0x6600)  //-26112, 创建失败
#define OPRT_SEM_WAIT_FAILED                    (-0x6601)  //-26113, wait失败
#define OPRT_SEM_POST_FAILED                    (-0x6602)  //-26114, post失败
#define OPRT_SEM_RELEASE_FAILED                 (-0x6603)  //-26115, 释放失败
#define OPRT_SEM_WAIT_TIMEOUT                   (-0x6604)  //-26116, 等待超时
#define OPRT_SEM_ERRCODE_MAX_CNT 5

/****************************************************************************
            the error code marco define for module QUEUE
****************************************************************************/
#define OPRT_QUEUE_CREAT_FAILED                 (-0x6700)  //-26368, 创建失败
#define OPRT_QUEUE_SEND_FAIL                    (-0x6701)  //-26369, send失败
#define OPRT_QUEUE_RECV_FAIL                    (-0x6702)  //-26370, recv失败
#define OPRT_QUEUE_ERRCODE_MAX_CNT 3

/****************************************************************************
            the error code marco define for module THRD
****************************************************************************/
#define OPRT_THRD_CREAT_FAILED                  (-0x6800)  //-26624, 创建失败
#define OPRT_THRD_RELEASE_FAILED                (-0x6801)  //-26625, 释放失败
#define OPRT_THRD_JUDGE_SELF_FAILED             (-0x6802)  //-26626, 判断是否self失败
#define OPRT_THRD_ERRCODE_MAX_CNT 3


/****************************************************************************
            the error code marco define for module FLASH
****************************************************************************/
#define OPRT_FLASH_READ_FAILED                  (-0x6a00)  //-27136, 读取flash失败
#define OPRT_FLASH_WRITE_FAILED                 (-0x6a01)  //-27137, 写入flash失败
#define OPRT_FLASH_ERASE_FAILED                 (-0x6a02)  //-27138, 擦除flash失败
#define OPRT_FLASH_ERRCODE_MAX_CNT 3

/****************************************************************************
            the error code marco define for module OTA
****************************************************************************/
#define OPRT_OTA_START_INFORM_FAILED            (-0x6b00)  //-27392, 升级启动通知失败
#define OPRT_OTA_PKT_SIZE_FAILED                (-0x6b01)  //-27393, 升级包尺寸非法
#define OPRT_OTA_PROCESS_FAILED                 (-0x6b02)  //-27394, 升级包下载写入失败
#define OPRT_OTA_VERIFY_FAILED                  (-0x6b03)  //-27395, 升级包校验失败
#define OPRT_OTA_END_INFORM_FAILED              (-0x6b04)  //-27396, 升级结束通知失败
#define OPRT_OTA_ERRCODE_MAX_CNT 5

/****************************************************************************
            the error code marco define for module _WD
****************************************************************************/
#define OPRT_WD_WD_INIT_FAILED                  (-0x6c00)  //-27648, watch dog初始化失败
#define OPRT_WD_ERRCODE_MAX_CNT 1

/****************************************************************************
            the error code marco define for module GPIO
****************************************************************************/
#define OPRT_GPIO_INOUT_SET_FAILED              (-0x6d00)  //-27904, GPIO INOUT设置失败
#define OPRT_GPIO_MODE_SET_FAILED               (-0x6d01)  //-27905, GPIO 模式设置失败
#define OPRT_GPIO_WRITE_FAILED                  (-0x6d02)  //-27906, GPIO 写入失败
#define OPRT_GPIO_IRQ_INIT_FAILED               (-0x6d03)  //-27907, GPIO 中断初始化失败
#define OPRT_GPIO_ERRCODE_MAX_CNT 4

/****************************************************************************
            the error code marco define for module UART
****************************************************************************/
#define OPRT_UART_INIT_FAILED                   (-0x6e00)  //-28160, UART初始化失败
#define OPRT_UART_DEINIT_FAILED                 (-0x6e01)  //-28161, UART释放失败
#define OPRT_UART_SEND_FAILED                   (-0x6e02)  //-28162, UART发送失败
#define OPRT_UART_READ_FAILED                   (-0x6e03)  //-28163, UART接收失败
#define OPRT_UART_ERRCODE_MAX_CNT 4

/****************************************************************************
            the error code marco define for module I2C
****************************************************************************/
#define OPRT_I2C_OPEN_FAILED                    (-0x6f00)  //-28416, I2C 打开失败
#define OPRT_I2C_CLOSE_FAILED                   (-0x6f01)  //-28417, I2C 关闭失败
#define OPRT_I2C_READ_FAILED                    (-0x6f02)  //-28418, I2C 读取失败
#define OPRT_I2C_WRITE_FAILED                   (-0x6f03)  //-28419, I2C 写入失败
#define OPRT_I2C_INVALID_PARM                   (-0x6f04)  //-28420, 参数无效
#define OPRT_I2C_INIT_FAILED                    (-0x6f05)  //-28421, 初始化失败
#define OPRT_I2C_DEINIT_FAILED                  (-0x6f06)  //-28422, 释放失败
#define OPRT_I2C_MODE_ERR                       (-0x6f07)  //-28423, 模式错误
#define OPRT_I2C_BUSY                           (-0x6f08)  //-28424, 忙
#define OPRT_I2C_TIMEOUT                        (-0x6f09)  //-28425, 超时
#define OPRT_I2C_MASTER_LOST_ARB                (-0x6f0a)  //-28426, 主机仲裁失败
#define OPRT_I2C_BUS_ERR                        (-0x6f0b)  //-28427, 总线错误
#define OPRT_I2C_TRANS_ERR                      (-0x6f0c)  //-28428, 传输错误
#define OPRT_I2C_ADDR_NO_ACK                    (-0x6f0d)  //-28429, 无ACK
#define OPRT_I2C_IRQ_INIT_FAILED                (-0x6f0e)  //-28430, 中断初始化失败
#define OPRT_I2C_RESERVE1_ERR                   (-0x6f0f)  //-28431, RESERVE ERR1
#define OPRT_I2C_RESERVE2_ERR                   (-0x6f10)  //-28432, RESERVE ERR2
#define OPRT_I2C_RESERVE3_ERR                   (-0x6f11)  //-28433, RESERVE ERR3
#define OPRT_I2C_ERRCODE_MAX_CNT 18

/****************************************************************************
            the error code marco define for module TRANSPORT
****************************************************************************/
#define OPRT_DNS_PARSED_FAILED               (-0x7102)  //-28930, DNS解析失败，请检查网络是否正常
#define OPRT_SOCK_CREAT_FAILED               (-0x7103)  //-28931, socket创建失败，请检查是否socket配置数量太小
#define OPRT_SOCK_SET_REUSE_FAILED           (-0x7104)  //-28932, socket set reuse 失败
#define OPRT_SOCK_SET_DISABLE_NAGLE_FAILED   (-0x7105)  //-28933, socket set disable nagle失败
#define OPRT_SOCK_SET_KEEP_ALIVE_FAILED      (-0x7106)  //-28934, socket set keep alive失败
#define OPRT_SOCK_SET_BLOCK_FAILED           (-0x7107)  //-28935, socket set block失败
#define OPRT_SOCK_NET_BIND_FAILED            (-0x7108)  //-28936, socket net bind失败
#define OPRT_SOCK_SET_TIMEOUT_FAILED         (-0x7109)  //-28937, socket set timeout失败
#define OPRT_TCP_CONNECD_FAILED              (-0x710a)  //-28938, tcp连接失败，请检查网络是否正常
#define OPRT_TCP_TLS_CONNECD_FAILED          (-0x710b)  //-28939, tcp tls连接失败，请检查网络是否正常
#define OPRT_PACK_SEND_FAILED                (-0x710c)  //-28940, 包发送失败，请检查网络是否正常
#define OPRT_ERRCODE_MAX_CNT 13

/****************************************************************************
            the error code marco define for module SPI
****************************************************************************/
#define OPRT_SPI_INIT_FAILED                    (-0x7201)  //-29185, 初始化失败
#define OPRT_SPI_DEINIT_FAILED                  (-0x7202)  //-29186, 释放失败
#define OPRT_SPI_MODE_ERR                       (-0x7203)  //-29187, 模式错误
#define OPRT_SPI_BUSY                           (-0x7204)  //-29188, 忙
#define OPRT_SPI_DATA_LOST                      (-0x7205)  //-29189, 数据丢失
#define OPRT_SPI_TIMEOUT                        (-0x7206)  //-29190, 超时
#define OPRT_SPI_BUS_ERR                        (-0x7207)  //-29191, 总线错误
#define OPRT_SPI_TRANS_ERR                      (-0x7208)  //-29192, 传输错误
#define OPRT_SPI_IRQ_ERR                        (-0x7209)  //-29193, 中断异常
#define OPRT_SPI_RESERVE1_ERR                   (-0x720a)  //-29194, RESERVE ERR1
#define OPRT_SPI_RESERVE2_ERR                   (-0x720b)  //-29195, RESERVE ERR2
#define OPRT_SPI_RESERVE3_ERR                   (-0x720c)  //-29196, RESERVE ERR3
#define OPRT_SPI_ERRCODE_MAX_CNT 13


/****************************************************************************
            the error code marco define for module PWM
****************************************************************************/
#define OPRT_PWM_INVALID_PARM                   (-0x7300)  //-29440, 参数无效
#define OPRT_PWM_INIT_FAILED                    (-0x7301)  //-29441, 初始化失败
#define OPRT_PWM_DEINIT_FAILED                  (-0x7302)  //-29442, 释放失败
#define OPRT_PWM_MODE_ERR                       (-0x7303)  //-29443, 模式错误
#define OPRT_PWM_BUSY                           (-0x7304)  //-29444, 忙
#define OPRT_PWM_IRQ_INIT_FAILED                (-0x7305)  //-29445, 中断初始化失败
#define OPRT_PWM_RESERVE1_ERR                   (-0x7306)  //-29446, RESERVE ERR1
#define OPRT_PWM_RESERVE2_ERR                   (-0x7307)  //-29447, RESERVE ERR2
#define OPRT_PWM_RESERVE3_ERR                   (-0x7308)  //-29448, RESERVE ERR3
#define OPRT_PWM_ERRCODE_MAX_CNT 9


/****************************************************************************
            the error code marco define for module ADC
****************************************************************************/
#define OPRT_ADC_INVALID_PARM                   (-0x7400)  //-29696, 参数无效
#define OPRT_ADC_INIT_FAILED                    (-0x7401)  //-29697, 初始化失败
#define OPRT_ADC_DEINIT_FAILED                  (-0x7402)  //-29698, 释放失败
#define OPRT_ADC_READ_FAILED                    (-0x7403)  //-29699, ADC读取失败
#define OPRT_ADC_MODE_ERR                       (-0x7404)  //-29700, 模式错误
#define OPRT_ADC_BUSY                           (-0x7405)  //-29701, 忙
#define OPRT_ADC_TIMEOUT                        (-0x7406)  //-29702, 超时
#define OPRT_ADC_IRQ_INIT_FAILED                (-0x7407)  //-29703, 中断初始化失败
#define OPRT_ADC_RESERVE1_ERR                   (-0x7408)  //-29704, RESERVE ERR1
#define OPRT_ADC_RESERVE2_ERR                   (-0x7409)  //-29705, RESERVE ERR2
#define OPRT_ADC_RESERVE3_ERR                   (-0x740a)  //-29706, RESERVE ERR3
#define OPRT_ADC_ERRCODE_MAX_CNT 11


/****************************************************************************
            the error code marco define for module DAC
****************************************************************************/
#define OPRT_DAC_INVALID_PARM                   (-0x7500)  //-29952, 参数无效
#define OPRT_DAC_INIT_FAILED                    (-0x7501)  //-29953, 初始化失败
#define OPRT_DAC_DEINIT_FAILED                  (-0x7502)  //-29954, 释放失败
#define OPRT_DAC_WRITE_FAILED                   (-0x7503)  //-29955, DAC写失败
#define OPRT_DAC_MODE_ERR                       (-0x7504)  //-29956, 模式错误
#define OPRT_DAC_BUSY                           (-0x7505)  //-29957, 忙
#define OPRT_DAC_TIMEOUT                        (-0x7506)  //-29958, 超时
#define OPRT_DAC_IRQ_INIT_FAILED                (-0x7507)  //-29959, 中断初始化失败
#define OPRT_DAC_RESERVE1_ERR                   (-0x7508)  //-29960, RESERVE ERR1
#define OPRT_DAC_RESERVE2_ERR                   (-0x7509)  //-29961, RESERVE ERR2
#define OPRT_DAC_RESERVE3_ERR                   (-0x750a)  //-29962, RESERVE ERR3
#define OPRT_DAC_ERRCODE_MAX_CNT 11


/****************************************************************************
            the error code marco define for module I2S
****************************************************************************/
#define OPRT_I2S_INVALID_PARM                   (-0x7600)  //-30208, 参数无效
#define OPRT_I2S_INIT_FAILED                    (-0x7601)  //-30209, 初始化失败
#define OPRT_I2S_DEINIT_FAILED                  (-0x7602)  //-30210, 释放失败
#define OPRT_I2S_WRITE_FAILED                   (-0x7603)  //-30211, I2S写入失败
#define OPRT_I2S_READ_FAILED                    (-0x7604)  //-30212, I2S读取失败
#define OPRT_I2S_MODE_ERR                       (-0x7605)  //-30213, 模式错误
#define OPRT_I2S_BUSY                           (-0x7606)  //-30214, 忙
#define OPRT_I2S_TIMEOUT                        (-0x7607)  //-30215, 超时
#define OPRT_I2S_DATA_LOST                      (-0x7608)  //-30216, 数据丢失
#define OPRT_I2S_TRANS_ERR                      (-0x7609)  //-30217, 传输错误
#define OPRT_I2S_IRQ_INIT_FAILED                (-0x760a)  //-30218, 中断初始化失败
#define OPRT_I2S_RESERVE1_ERR                   (-0x760b)  //-30219, RESERVE ERR1
#define OPRT_I2S_RESERVE2_ERR                   (-0x760c)  //-30220, RESERVE ERR2
#define OPRT_I2S_RESERVE3_ERR                   (-0x760d)  //-30221, RESERVE ERR3
#define OPRT_I2S_ERRCODE_MAX_CNT 14


#define FUNC_CALL_ERR_RETURN(func)\
do{\
    ret = (func);\
    if (OPRT_OK != (ret)){\
        return (ret);\
    }\
}while(0)


#ifdef __cplusplus
}
#endif

#endif
