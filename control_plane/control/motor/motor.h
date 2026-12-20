#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>
#include "shared/err_code.h"
#include "control/pid/pid.h"

/**
 * @brief 电机只读参数
 */
typedef struct {
    uint8_t  pwm_channel;   /**< PWM 通道号，合法范围由底层 HAL 配置决定 */
    uint8_t  encoder_id;    /**< 编码器编号，合法范围由底层 HAL 配置决定 */
    int8_t   encoder_dir;   /**< 编码器方向，常用取值 +1 或 -1 */
    uint16_t pwm_max;       /**< 电机 PWM duty 上限 */
} motor_param_t;

/**
 * @brief 电机运行时状态
 */
typedef struct {
    int32_t      encoder_count;  /**< 编码器原始计数反馈 */
    float        speed;          /**< 编码器换算后的速度反馈 */
    float        target_speed;   /**< 目标速度输入 */
    uint16_t     pwm_duty;       /**< 当前 PWM 输出值 */
    pid_handle_t *pid;           /**< 嵌套的下层 PID 句柄 */
} motor_runtime_t;

/**
 * @brief 电机句柄
 */
typedef struct {
    motor_param_t   *object_param;    /**< 只读参数 */
    motor_runtime_t *object_runtime;  /**< 运行时状态 */
} motor_handle_t;

/**
 * @brief 电机单步控制
 * @param handle 电机句柄，runtime 中 target_speed 为输入，
 *               speed/pwm_duty 为反馈与输出，pid 为嵌套 PID 句柄
 * @return ERR_OK 成功；ERR_HANDLE_* 句柄错误；子步骤错误码按原值上抛
 * @note   单步推进；函数内不保留静态状态，可重入；
 *         速度反馈可由编码器 HAL 或上层观测器提供，避免对原始计数直接差分
 */
err_code_t motor_step(motor_handle_t *handle);

#endif
