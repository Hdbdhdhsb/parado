#ifndef HAL_TYPES_H
#define HAL_TYPES_H

#include <stdint.h>

/* 以下数量与上限为暂定值，硬件确认后可调整 */
#define HAL_PWM_CHANNEL_COUNT   4U
#define HAL_ENCODER_COUNT       2U
#define HAL_PWM_DUTY_MAX        1000U

/**
 * @brief IMU 原始采样数据
 * @note  各轴数值的物理单位与量程由具体 IMU 器件和驱动配置决定
 */
typedef struct {
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
} hal_imu_raw_t;

/**
 * @brief IMU 姿态角
 * @note  roll/pitch/yaw 单位均为度(deg)，
 *        角度范围与坐标轴定义由底层解算配置决定
 */
typedef struct {
    float roll;
    float pitch;
    float yaw;
} hal_imu_angle_t;

#endif
