#ifndef CONTROL_THREAD_H
#define CONTROL_THREAD_H

#include <stdint.h>
#include "shared/err_code.h"
#include "shared/shared_plane.h"
#include "shared/error_ring.h"
#include "control/vehicle/vehicle.h"

/**
 * @brief 控制线程只读参数
 */
typedef struct {
    uint32_t period_us;   /**< 控制周期，单位 us，400Hz 对应 2500 */
} control_thread_param_t;

/**
 * @brief 控制线程运行时状态
 */
typedef struct {
    vehicle_handle_t *vehicle;       /**< 车辆控制句柄 */
    shared_plane_t   *shared_plane;  /**< 共享命令/状态区 */
    error_ring_t     *error_ring;    /**< 错误环形缓冲 */
} control_thread_runtime_t;

/**
 * @brief 控制线程句柄
 */
typedef struct {
    control_thread_param_t   *object_param;    /**< 只读参数 */
    control_thread_runtime_t *object_runtime;  /**< 运行时状态 */
} control_thread_handle_t;

/**
 * @brief 控制线程单步执行
 * @param handle 控制线程句柄
 * @return ERR_OK 成功；ERR_HANDLE_* 句柄错误；子步骤错误码按原值上抛
 * @note   单步推进；函数内不保留静态状态，可重入；
 *         单步内读取最新命令、推进 vehicle_step、写回共享状态，
 *         并将步骤错误码写入 error_ring
 */
err_code_t control_thread_step(control_thread_handle_t *handle);

#endif
