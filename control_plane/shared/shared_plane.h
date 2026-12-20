#ifndef SHARED_PLANE_H
#define SHARED_PLANE_H

#include <stdint.h>
#include "shared/err_code.h"

/**
 * @brief 控制平面命令
 * @note  由决策线程写入，控制线程读取
 */
typedef struct {
    float speed;          /**< 目标线速度，单位 m/s */
    float angular_speed;  /**< 目标角速度，单位 rad/s */
} shared_cmd_t;

/**
 * @brief 控制平面状态
 * @note  由控制线程写入，决策线程读取
 */
typedef struct {
    float speed;          /**< 当前线速度，单位 m/s */
    float steer_angle;    /**< 当前前轮转角，单位 deg */
    float yaw;            /**< 当前航向角，单位 deg */
    float yaw_rate;       /**< 当前航向角速度，单位 deg/s */
} shared_state_t;

/**
 * @brief 命令与状态双槽共享区
 */
typedef struct {
    shared_cmd_t   cmd[2];          /**< 命令双槽 */
    shared_state_t state[2];        /**< 状态双槽 */
    volatile uint8_t cmd_latest;    /**< 当前有效命令槽号 */
    volatile uint8_t state_latest;  /**< 当前有效状态槽号 */
} shared_plane_t;

/**
 * @brief 初始化共享区
 * @param plane 共享区指针
 * @return ERR_OK 成功；ERR_NULL_PTR plane 为空
 * @note   清空槽位并重置有效槽号
 */
err_code_t shared_plane_init(shared_plane_t *plane);

/**
 * @brief 写入最新命令
 * @param plane 共享区指针
 * @param cmd   待写入命令
 * @return ERR_OK 成功；ERR_NULL_PTR 参数为空
 * @note   单写者场景下写入非活动槽并更新有效槽号
 */
err_code_t shared_plane_write_cmd(shared_plane_t *plane, const shared_cmd_t *cmd);

/**
 * @brief 读取最新命令
 * @param plane 共享区指针
 * @param cmd   输出命令
 * @return ERR_OK 成功；ERR_NULL_PTR 参数为空
 * @note   读取当前有效槽的副本
 */
err_code_t shared_plane_read_cmd(shared_plane_t *plane, shared_cmd_t *cmd);

/**
 * @brief 写入最新状态
 * @param plane 共享区指针
 * @param state 待写入状态
 * @return ERR_OK 成功；ERR_NULL_PTR 参数为空
 * @note   控制线程写入非活动槽并更新有效槽号
 */
err_code_t shared_plane_write_state(shared_plane_t *plane, const shared_state_t *state);

/**
 * @brief 读取最新状态
 * @param plane 共享区指针
 * @param state 输出状态
 * @return ERR_OK 成功；ERR_NULL_PTR 参数为空
 * @note   读取当前有效槽的副本
 */
err_code_t shared_plane_read_state(shared_plane_t *plane, shared_state_t *state);

#endif
