#include "control/pid/pid.h"

/*位置式pid常量初始化*/
err_code_t POS_PID_INIT(pid_handle_t *POS_PID)
{
    if (POS_PID == NULL)                 return ERR_HANDLE_NULL;
    if (POS_PID->object_param == NULL)   return ERR_HANDLE_PARAM_NULL;
    if (POS_PID->object_runtime == NULL) return ERR_HANDLE_RUNTIME_NULL;

    POS_PID->object_param->kp           = PID_POS_KP;
    POS_PID->object_param->ki           = PID_POS_KI;
    POS_PID->object_param->kd           = PID_POS_KD;
    POS_PID->object_param->dt           = PID_POS_DT;
    POS_PID->object_param->out_min      = PID_POS_OUT_MIN;
    POS_PID->object_param->out_max      = PID_POS_OUT_MAX;
    POS_PID->object_param->integral_min = PID_POS_INT_MIN;
    POS_PID->object_param->integral_max = PID_POS_INT_MAX;

    return ERR_OK;
}

/*位置式pid周期结论*/
err_code_t POS_PID_STEP(pid_handle_t *POS_PIN)
{
    
}