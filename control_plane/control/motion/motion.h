#ifndef MOTION_H
#define MOTION_H

#include "shared/err_code.h"

/**
 * @brief 运动状态只读参数
 */
typedef struct {
    float yaw_offset;   /**< 航向零位偏置，单位 deg */
} motion_param_t;

/**
 * @brief 运动状态运行时数据
 */
typedef struct {
    float roll;         /**< 横滚角，单位 deg */
    float pitch;        /**< 俯仰角，单位 deg */
    float yaw;          /**< 航向角，单位 deg */
    float yaw_rate;     /**< 航向角速度，单位 deg/s */
    float vx;           /**< 纵向速度估计，单位 m/s */
    float vy;           /**< 横向速度估计，单位 m/s */
} motion_runtime_t;

/**
 * @brief 运动状态句柄
 */
typedef struct {
    motion_param_t   *object_param;    /**< 只读参数 */
    motion_runtime_t *object_runtime;  /**< 运行时状态 */
} motion_handle_t;

/**
 * @brief 运动状态单步更新
 * @param handle 运动状态句柄
 * @return ERR_OK 成功；ERR_HANDLE_* 句柄错误；
 *         IMU 读取相关错误码按原值上抛
 * @note   单步推进；函数内不保留静态状态，可重入；
 *         通过 IMU HAL 读取姿态并更新 motion_runtime
 */
err_code_t motion_step(motion_handle_t *handle);

#endif
