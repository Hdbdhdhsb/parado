#ifndef ERROR_RING_H
#define ERROR_RING_H

#include <stdint.h>
#include "shared/err_code.h"

#ifndef ERROR_RING_CAPACITY
#define ERROR_RING_CAPACITY 64U
#endif

/**
 * @brief 错误环形缓冲记录
 */
typedef struct {
    err_code_t code;         /**< 错误码 */
    uint32_t   timestamp_ms; /**< 记录时刻，单位 ms */
} error_ring_entry_t;

/**
 * @brief 错误环形缓冲
 */
typedef struct {
    error_ring_entry_t entries[ERROR_RING_CAPACITY]; /**< 环形缓冲区 */
    volatile uint32_t  head; /**< 写端索引 */
    volatile uint32_t  tail; /**< 读端索引 */
} error_ring_t;

/**
 * @brief 初始化错误环形缓冲
 * @param ring 环形缓冲指针
 * @return ERR_OK 成功；ERR_NULL_PTR ring 为空
 * @note   重置读写索引
 */
err_code_t error_ring_init(error_ring_t *ring);

/**
 * @brief 写入一条错误记录
 * @param ring         环形缓冲指针
 * @param code         错误码
 * @param timestamp_ms 记录时刻，单位 ms
 * @return ERR_OK 写入成功；ERR_NULL_PTR ring 为空；
 *         ERR_QUEUE_FULL 缓冲区已满
 * @note   写端推进 head；缓冲区满时返回错误而不阻塞调用线程
 */
err_code_t error_ring_push(error_ring_t *ring, err_code_t code, uint32_t timestamp_ms);

/**
 * @brief 读取一条错误记录
 * @param ring  环形缓冲指针
 * @param entry 输出记录
 * @return ERR_OK 读取成功；ERR_NULL_PTR 参数为空；
 *         ERR_QUEUE_EMPTY 缓冲区为空
 * @note   读端推进 tail
 */
err_code_t error_ring_pop(error_ring_t *ring, error_ring_entry_t *entry);

#endif
