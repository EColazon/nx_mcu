#include "common.h"

/**
 * @brief  初始化循环队列
 * @note   
 * @param  *rb: 实例化
 * @retval None
 */
void circular_queue_init(CIRCULAR_QUEUE_S *rb, uint8_t *buff, uint32_t size)
{
    rb->pbuff = buff;
    rb->pbuff_size = size;
    rb->front = 0;
    rb->rear = 0;
    rb->length = 0;
}

/**
 * @brief  判断队列是否为空
 * @note   
 * @param  *rb: 结构体指针
 * @retval 返回0和1,1代表空，0代表非空
 */
CIRCULAR_QUEUE_STATUS_E circular_queue_is_empty(CIRCULAR_QUEUE_S *rb)
{
  return (rb->front == rb->rear) ? CQ_STATUS_IS_EMPTY : CQ_STATUS_OK;
}

/**
 * @brief  判断队列是否为满
 * @note   
 * @param  *rb: 结构体指针
 * @retval 返回0和1,1代表满，0代表非满
 */
CIRCULAR_QUEUE_STATUS_E circular_queue_is_full(CIRCULAR_QUEUE_S *rb)
{
  return ((rb->rear + 1) % rb->pbuff_size == rb->front) ? CQ_STATUS_IS_FULL : CQ_STATUS_OK;
}

/**
 * @brief  入队
 * @note   
 * @param  *rb: 结构体指针
 * @param  item: 要存入的数据
 * @retval None
 */
CIRCULAR_QUEUE_STATUS_E circular_queue_in(CIRCULAR_QUEUE_S *rb, uint8_t data)
{
    if(CQ_STATUS_OK != circular_queue_is_full(rb))
    {
        return CQ_STATUS_IS_FULL;
    }
        
    rb->pbuff[rb->rear] = data;
    rb->rear = (rb->rear + 1) % rb->pbuff_size;
    rb->length++;
    return CQ_STATUS_OK;
}

/**
 * @brief  出队
 * @note   
 * @param  *rb: 结构体指针
 * @retval 返回队列中的数据
 */
CIRCULAR_QUEUE_STATUS_E circular_queue_out(CIRCULAR_QUEUE_S *rb, uint8_t *data)
{
    if(CQ_STATUS_OK != circular_queue_is_empty(rb))
    {
        return CQ_STATUS_IS_EMPTY;
    }
    
    *data = rb->pbuff[rb->front];
    rb->front = (rb->front + 1) % rb->pbuff_size;
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    rb->length--;
    __set_PRIMASK(primask);
    //atomic_decrement(&rb->length);
    return CQ_STATUS_OK;
}

