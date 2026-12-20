#ifndef HAL_PWM_H
#define HAL_PWM_H

#include <stdint.h>
#include "shared/err_code.h"
#include "hal/hal_types.h"

/**
 * @brief 设置指定 PWM 通道的占空比
 * @param channel PWM 通道号，取值范围 0 ~ HAL_PWM_CHANNEL_COUNT - 1
 * @param duty    占空比数值，取值范围 0 ~ HAL_PWM_DUTY_MAX，
 *                0 对应 0% 输出，HAL_PWM_DUTY_MAX 对应满占空比输出
 * @return ERR_OK             设置成功
 *         ERR_INVALID_PARAM  通道号非法
 *         ERR_OUT_OF_RANGE   占空比超出范围
 *         ERR_PWM_FAULT      PWM 通道或定时器异常
 *         ERR_NOT_SUPPORTED  当前平台不支持该通道
 * @note   通道频率和输出极性由底层 BSP 初始化配置决定
 */
err_code_t pwm_set_duty(uint8_t channel, uint16_t duty);

#endif
