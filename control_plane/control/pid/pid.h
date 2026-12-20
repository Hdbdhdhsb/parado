#ifndef PID_H
#define PID_H

#include "config/pid_config.h"
#include "shared/err_code.h"

typedef struct {
    float kp;
    float ki;
    float kd;
    float dt;
    float out_min;
    float out_max;
    float integral_min;
    float integral_max;
} pid_param_t;

typedef struct {
    float target;
    float feedback;
    float err;
    float last_err;
    float integral;
    float output;
} pid_runtime_t;

typedef struct {
    pid_param_t   *object_param;
    pid_runtime_t *object_runtime;
} pid_handle_t;

/**
 * @brief 位置式 PID 参数初始化
 * @param POS_PID PID 句柄，object_param 与 object_runtime 需要已绑定
 * @return ERR_OK 成功；ERR_HANDLE_NULL 句柄为空；
 *         ERR_HANDLE_PARAM_NULL 参数区为空；
 *         ERR_HANDLE_RUNTIME_NULL 运行时区为空
 * @note   初始化 object_param，不修改运行时状态
 */
err_code_t POS_PID_INIT(pid_handle_t *POS_PID);

/**
 * @brief 位置式 PID 单步计算
 * @param POS_PID PID 句柄，runtime 中 target/feedback 为输入，output 为输出
 * @return ERR_OK 成功；ERR_HANDLE_* 句柄错误；
 *         ERR_CTRL_DT_INVALID 控制周期非法
 * @note   单步推进；函数内不保留静态状态，可重入；
 *         积分项与上次误差保存在 handle->object_runtime
 */
err_code_t POS_PID_STEP(pid_handle_t *POS_PID);

#endif