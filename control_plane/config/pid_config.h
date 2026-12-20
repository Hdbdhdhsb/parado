#ifndef PID_CONFIG_H
#define PID_CONFIG_H

/* ===== 位置式 PID ===== */
#define PID_POS_KP          0.0f
#define PID_POS_KI          0.0f
#define PID_POS_KD          0.0f
#define PID_POS_DT          0.0025f    /* 400Hz */
#define PID_POS_OUT_MIN    -100.0f
#define PID_POS_OUT_MAX     100.0f
#define PID_POS_INT_MIN    -50.0f
#define PID_POS_INT_MAX     50.0f

#endif