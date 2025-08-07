#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#include "common.h"

typedef enum tagCIRCULAR_QUEUE_STATUS
{
    CQ_STATUS_OK = 0,
    CQ_STATUS_IS_FULL,
    CQ_STATUS_IS_EMPTY          
}CIRCULAR_QUEUE_STATUS_E;

typedef struct tagCIRCULAR_QUEUE
{
    uint8_t *pbuff; // 队列Buff  
    uint32_t pbuff_size; // 队列Buff的大小
    uint32_t front;   // 队列头位置
    uint32_t rear;   // 队列尾位置
    volatile uint32_t length; // 队列中已存数据长度  
}CIRCULAR_QUEUE_S;

/**
 * @brief  初始化循环队列
 * @note   
 * @param  *rb: 实例化
 * @retval None
 */

void circular_queue_init(CIRCULAR_QUEUE_S *rb, uint8_t *buff, uint32_t size);

/**
 * @brief  判断队列是否为空
 * @note   
 * @param  *rb: 结构体指针
 * @retval 返回0和1,1代表空，0代表非空
 */
CIRCULAR_QUEUE_STATUS_E circular_queue_is_empty(CIRCULAR_QUEUE_S *rb);

/**
 * @brief  判断队列是否为满
 * @note   
 * @param  *rb: 结构体指针
 * @retval 返回0和1,1代表满，0代表非满
 */
CIRCULAR_QUEUE_STATUS_E circular_queue_is_full(CIRCULAR_QUEUE_S *rb);

/**
 * @brief  入队
 * @note   
 * @param  *rb: 结构体指针
 * @param  item: 要存入的数据
 * @retval None
 */
CIRCULAR_QUEUE_STATUS_E circular_queue_in(CIRCULAR_QUEUE_S *rb, uint8_t data);

/**
 * @brief  出队
 * @note   
 * @param  *rb: 结构体指针
 * @retval 返回队列中的数据
 */
CIRCULAR_QUEUE_STATUS_E circular_queue_out(CIRCULAR_QUEUE_S *rb, uint8_t *data);
#endif /* CIRCULAR_QUEUE_H */


