#ifndef VEHICLE_H
#define VEHICLE_H

#include "shared/err_code.h"
#include "control/motor/motor.h"
#include "control/servo/servo.h"
#include "control/motion/motion.h"

/**
 * @brief 车辆只读参数
 */
typedef struct {
    float wheelbase;        /**< 轴距，长度单位按配置约定 */
    float track_width;      /**< 轮距，长度单位按配置约定 */
    float max_steer_angle;  /**< 前轮最大转角，单位 deg */
} vehicle_param_t;

/**
 * @brief 车辆运行时状态
 */
typedef struct {
    motor_handle_t  *motor_left;      /**< 左后电机句柄 */
    motor_handle_t  *motor_right;     /**< 右后电机句柄 */
    servo_handle_t  *steer_servo;     /**< 前轮转向舵机句柄 */
    motion_handle_t *motion;          /**< 运动状态句柄 */

    float target_speed;               /**< 整车目标速度输入 */
    float target_steer_angle;         /**< 目标前轮转角输入，单位 deg */
} vehicle_runtime_t;

/**
 * @brief 车辆句柄
 */
typedef struct {
    vehicle_param_t   *object_param;    /**< 只读参数 */
    vehicle_runtime_t *object_runtime;  /**< 运行时状态 */
} vehicle_handle_t;

/**
 * @brief 车辆单步控制
 * @param handle 车辆句柄，runtime 中 target_speed/target_steer_angle 为输入
 * @return ERR_OK 成功；ERR_HANDLE_* 句柄错误；子步骤错误码按原值上抛
 * @note   单步推进；函数内不保留静态状态，可重入；
 *         完成运动状态更新、阿克曼分配、转角限幅及下层电机/舵机单步
 */
err_code_t vehicle_step(vehicle_handle_t *handle);

#endif
