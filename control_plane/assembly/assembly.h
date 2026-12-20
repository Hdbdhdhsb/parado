#ifndef ASSEMBLY_H
#define ASSEMBLY_H

#include "shared/err_code.h"
#include "control/pid/pid.h"
#include "control/motor/motor.h"
#include "control/servo/servo.h"
#include "control/motion/motion.h"
#include "control/vehicle/vehicle.h"
#include "shared/shared_plane.h"
#include "shared/error_ring.h"
#include "app/control_thread.h"

extern pid_handle_t POS_PID;                   // 位置式 PID 句柄
extern motor_handle_t MOTOR_LEFT;              // 左后电机句柄
extern motor_handle_t MOTOR_RIGHT;             // 右后电机句柄
extern servo_handle_t STEER_SERVO;             // 前轮转向舵机句柄
extern motion_handle_t MOTION;                 // 运动状态句柄
extern vehicle_handle_t VEHICLE;               // 车辆控制句柄
extern shared_plane_t SHARED_PLANE;            // 命令与状态共享区
extern error_ring_t ERROR_RING;                // 错误环形缓冲
extern control_thread_handle_t CONTROL_THREAD; // 控制线程句柄

/**
 * @brief 装配并初始化控制平面句柄
 * @return ERR_OK 成功；其他错误码按具体失败步骤返回
 * @note   仅提供声明，实现放在后续 assembly.c 中
 */
err_code_t assembly_init(void);

#endif