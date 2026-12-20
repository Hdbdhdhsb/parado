#ifndef HAL_IMU_H
#define HAL_IMU_H

#include <stdint.h>
#include "shared/err_code.h"
#include "hal/hal_types.h"

/**
 * @brief 读取 IMU 原始采样数据
 * @param raw 输出参数，返回加速度计与陀螺仪原始值
 * @return ERR_OK                  读取成功
 *         ERR_NULL_PTR           raw 为空指针
 *         ERR_TIMEOUT            等待 IMU 数据超时
 *         ERR_IMU_FAULT          IMU 硬件或通信异常
 *         ERR_IMU_DATA_INVALID   原始数据异常
 * @note   各轴量纲与量程由具体 IMU 器件配置决定
 */
err_code_t imu_read_raw(hal_imu_raw_t *raw);

/**
 * @brief 读取 IMU 解算后的姿态角
 * @param angle 输出参数，返回 roll/pitch/yaw 角度，单位度(deg)
 * @return ERR_OK                    读取成功
 *         ERR_NULL_PTR              angle 为空指针
 *         ERR_TIMEOUT               等待 IMU 数据超时
 *         ERR_IMU_FAULT             IMU 硬件或通信异常
 *         ERR_IMU_NOT_CALIBRATED    IMU 尚未完成标定
 *         ERR_IMU_DATA_INVALID      姿态数据异常
 * @note   角度范围与坐标轴定义由底层解算配置决定
 */
err_code_t imu_read_angle(hal_imu_angle_t *angle);

#endif
