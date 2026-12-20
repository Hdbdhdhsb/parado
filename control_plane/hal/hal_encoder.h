#ifndef HAL_ENCODER_H
#define HAL_ENCODER_H

#include <stdint.h>
#include "shared/err_code.h"
#include "hal/hal_types.h"

/**
 * @brief 读取指定编码器的原始计数
 * @param encoder_id 编码器编号，取值范围 0 ~ HAL_ENCODER_COUNT - 1
 * @param count      输出参数，返回当前累计计数值，带符号
 * @return ERR_OK                     读取成功
 *         ERR_NULL_PTR               count 为空指针
 *         ERR_INVALID_PARAM          encoder_id 非法
 *         ERR_ENCODER_FAULT          编码器硬件异常
 *         ERR_ENCODER_DATA_INVALID   计数值异常
 * @note   计数值方向与编码器接线及驱动计数方向一致
 */
err_code_t encoder_read_count(uint8_t encoder_id, int32_t *count);

/**
 * @brief 读取指定编码器的速度
 * @param encoder_id 编码器编号，取值范围 0 ~ HAL_ENCODER_COUNT - 1
 * @param speed      输出参数，返回换算后的速度值，带符号
 * @return ERR_OK                     读取成功
 *         ERR_NULL_PTR               speed 为空指针
 *         ERR_INVALID_PARAM          encoder_id 非法
 *         ERR_ENCODER_FAULT          编码器硬件异常
 *         ERR_ENCODER_DATA_INVALID   速度数据异常
 * @note   速度单位与换算系数由底层驱动配置决定；
 *         若上层采用观测器估算速度，可只使用 encoder_read_count
 */
err_code_t encoder_read_speed(uint8_t encoder_id, float *speed);

#endif
