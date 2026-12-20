#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>
#include "shared/err_code.h"

/**
 * @brief 舵机只读参数
 */
typedef struct {
    uint8_t  pwm_channel;     /**< 舵机 PWM 通道号 */
    float    angle_min;       /**< 最小目标角度，单位 deg */
    float    angle_max;       /**< 最大目标角度，单位 deg */
    uint16_t pwm_min_duty;    /**< angle_min 对应的 PWM duty */
    uint16_t pwm_max_duty;    /**< angle_max 对应的 PWM duty */
} servo_param_t;

/**
 * @brief 舵机运行时状态
 */
typedef struct {
    float    target_angle;    /**< 目标角度输入，单位 deg */
    float    feedback_angle;  /**< 当前角度反馈或估计值，单位 deg */
    uint16_t pwm_duty;        /**< 当前 PWM duty 输出 */
} servo_runtime_t;

/**
 * @brief 舵机句柄
 */
typedef struct {
    servo_param_t   *object_param;    /**< 只读参数 */
    servo_runtime_t *object_runtime;  /**< 运行时状态 */
} servo_handle_t;

/**
 * @brief 舵机单步控制
 * @param handle 舵机句柄，runtime 中 target_angle 为输入，
 *               feedback_angle/pwm_duty 为反馈与输出
 * @return ERR_OK 成功；ERR_HANDLE_* 句柄错误；
 *         ERR_SERVO_ANGLE_LIMIT 目标角度超出范围（告警）；
 *         ERR_SERVO_FAULT 舵机或 PWM 输出异常
 * @note   单步推进；函数内不保留静态状态，可重入；
 *         角度到 duty 的映射按参数区线性换算
 */
err_code_t servo_step(servo_handle_t *handle);

#endif
