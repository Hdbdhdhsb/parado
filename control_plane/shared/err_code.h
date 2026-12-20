#ifndef ERR_CODE_H
#define ERR_CODE_H

#define NULL 0
/**
  * @brief 统一错误码
  * @note  约定 0 为成功
  *        标注 [warning] 的条目作为告警而非致命错误，
  *        若工程区分 error/warning，可移入 warning_code_t
  */
typedef enum {
    ERR_OK = 0,                             /**< @brief 成功 */

    /* ================= 通用错误：-1 ~ -99 ================= */
    ERR_FAILED              = -1,           /**< @brief 通用失败，无更具体原因时使用 */
    ERR_INVALID_PARAM       = -2,           /**< @brief 入参非法，如取值范围错误、类型不符 */
    ERR_NULL_PTR            = -3,           /**< @brief 传入空指针 */
    ERR_NOT_INIT            = -4,           /**< @brief 模块/句柄尚未初始化就调用 */
    ERR_ALREADY_INIT        = -5,           /**< @brief 重复初始化 */
    ERR_BUSY                = -6,           /**< @brief 资源忙，如驱动正在传输、锁未释放 */
    ERR_TIMEOUT             = -7,           /**< @brief 通用超时，等待事件/响应未在期限内完成 */
    ERR_OUT_OF_RANGE        = -8,           /**< @brief 数值越界，如索引、角度、速度超范围 */
    ERR_NOT_SUPPORTED       = -9,           /**< @brief 当前平台/配置不支持该功能 */
    ERR_INVALID_STATE       = -10,          /**< @brief 当前状态不允许该操作，如未使能就下发指令 */
    ERR_NO_RESOURCE         = -11,          /**< @brief 资源不足，如内存、通道、句柄池耗尽 */
    ERR_OVERFLOW            = -12,          /**< @brief 上溢，如计数器、缓冲区写满 */
    ERR_UNDERFLOW           = -13,          /**< @brief 下溢，如缓冲区读空、计数减到负 */
    ERR_NOT_FOUND           = -14,          /**< @brief 查找对象不存在，如设备ID、配置项缺失 */
    ERR_CONFLICT            = -15,          /**< @brief 资源冲突，如通道被占用、地址冲突 */
    ERR_IO                  = -16,          /**< @brief 通用IO错误，无法归类到底层具体外设时使用 */
    ERR_UNKNOWN             = -17,          /**< @brief 未知错误，兜底使用 */

    /* ================= 参数/配置：-100 ~ -199 ================= */
    ERR_PARAM_INVALID       = -100,         /**< @brief 参数校验失败，如范围、互斥关系不满足 */
    ERR_PARAM_MISSING       = -101,         /**< @brief 必填参数缺失 */
    ERR_PARAM_CRC           = -102,         /**< @brief 参数区CRC校验失败，常见于从Flash加载 */
    ERR_PARAM_VERSION       = -103,         /**< @brief 参数版本不匹配，需迁移或恢复默认 */
    ERR_CONFIG_INVALID      = -104,         /**< @brief 配置文件/配置结构整体非法 */

    /* ================= 句柄：-200 ~ -299 ================= */
    ERR_HANDLE_NULL         = -200,         /**< @brief 句柄指针为空 */
    ERR_HANDLE_PARAM_NULL   = -201,         /**< @brief 句柄内 object_param 为空，未绑定只读参数 */
    ERR_HANDLE_RUNTIME_NULL = -202,         /**< @brief 句柄内 object_runtime 为空，未绑定运行时 */
    ERR_HANDLE_NOT_BOUND    = -203,         /**< @brief 句柄嵌套的下层句柄未绑定，如 motor.pid == NULL */
    ERR_HANDLE_TYPE_MISMATCH= -204,         /**< @brief 句柄类型不匹配，如把舵机句柄当电机句柄用 */
    ERR_HANDLE_REINIT       = -205,         /**< @brief 句柄被重复创建/重复装配 */

    /* ================= 硬件/外设：-300 ~ -399 ================= */
    ERR_HW_FAULT            = -300,         /**< @brief 通用硬件故障，无法归类时使用 */
    ERR_HW_NOT_READY        = -301,         /**< @brief 外设未就绪，如时钟未稳定、电源未建立 */
    ERR_PWM_FAULT           = -302,         /**< @brief PWM通道故障，如通道非法、定时器异常 */
    ERR_ENCODER_FAULT       = -303,         /**< @brief 编码器硬件故障，如无信号、计数异常跳变 */
    ERR_ADC_FAULT           = -304,         /**< @brief ADC采样故障，如通道错误、采样超时 */
    ERR_GPIO_FAULT          = -305,         /**< @brief GPIO配置或读写异常 */
    ERR_CLOCK_FAULT         = -306,         /**< @brief 时钟源/时钟树异常 */

    /* ================= 通信：-400 ~ -499 ================= */
    ERR_COMM_FAULT          = -400,         /**< @brief 通用通信故障 */
    ERR_UART_FAULT          = -401,         /**< @brief UART故障，如帧错误、溢出、线路断开 */
    ERR_I2C_FAULT           = -402,         /**< @brief I2C故障，如NACK、总线忙、仲裁丢失 */
    ERR_SPI_FAULT           = -403,         /**< @brief SPI故障，如MISO无响应、模式配置错误 */
    ERR_CAN_FAULT           = -404,         /**< @brief CAN故障，如Bus-Off、错误被动、无ACK */
    ERR_FRAME_ERROR         = -405,         /**< @brief 帧格式错误，如帧头/帧尾不匹配 */
    ERR_CRC_ERROR           = -406,         /**< @brief 通信帧CRC校验失败 */
    ERR_CHECKSUM_ERROR      = -407,         /**< @brief 通信帧校验和错误 */
    ERR_LENGTH_ERROR        = -408,         /**< @brief 帧长度非法，如过短/过长/与实际不符 */
    ERR_SEQUENCE_ERROR      = -409,         /**< @brief 序号不连续，如丢包、乱序 */
    ERR_QUEUE_FULL          = -410,         /**< @brief 发送/接收队列已满 */
    ERR_QUEUE_EMPTY         = -411,         /**< @brief 队列为空，无可取数据 */
    ERR_ACK_TIMEOUT         = -412,         /**< @brief 等待应答超时 */

    /* ================= 传感器：-500 ~ -599 ================= */
    ERR_SENSOR_FAULT        = -500,         /**< @brief 通用传感器故障 */
    ERR_SENSOR_NOT_CALIBRATED = -501,       /**< @brief 传感器未标定，数据不可信 */
    ERR_SENSOR_DATA_INVALID = -502,         /**< @brief 传感器数据非法，如NaN、超量程、跳变 */
    ERR_SENSOR_SATURATED    = -503,         /**< @brief 传感器饱和，如ADC打满、量程到顶 */
    ERR_IMU_FAULT           = -510,         /**< @brief IMU硬件故障，如自检失败、通信中断 */
    ERR_IMU_NOT_CALIBRATED  = -511,         /**< @brief IMU未完成零偏/安装偏置标定 */
    ERR_IMU_DATA_INVALID    = -512,         /**< @brief IMU解算数据非法，如姿态角跳变、四元数异常 */
    ERR_ENCODER_DATA_INVALID= -520,         /**< @brief 编码器数据非法，如方向突变、长时间无变化 */

    /* ================= 控制：-600 ~ -699 ================= */
    ERR_CTRL_FAULT          = -600,         /**< @brief 通用控制故障 */
    ERR_CTRL_SATURATED      = -601,         /**< @brief [warning] 控制输出饱和，如PWM打满、积分饱和 */
    ERR_CTRL_WINDUP         = -602,         /**< @brief 积分饱和（windup）需抗饱和处理 */
    ERR_CTRL_DT_INVALID     = -603,         /**< @brief 控制周期非法，如dt<=0或与调度周期不符 */
    ERR_PID_FAULT           = -610,         /**< @brief 通用PID故障 */
    ERR_PID_PARAM_INVALID   = -611,         /**< @brief PID参数非法，如kp/ki/kd为NaN、限幅上下限颠倒 */
    ERR_PID_OUTPUT_LIMIT    = -612,         /**< @brief [warning] PID输出触发限幅 */

    /* ================= 执行器：-700 ~ -799 ================= */
    ERR_ACTUATOR_FAULT      = -700,         /**< @brief 通用执行器故障 */
    ERR_MOTOR_FAULT         = -710,         /**< @brief 通用电机故障 */
    ERR_MOTOR_STALL         = -711,         /**< @brief 电机堵转，如速度长期为0而PWM很大 */
    ERR_MOTOR_OVERCURRENT   = -712,         /**< @brief 电机过流 */
    ERR_MOTOR_OVERTEMP      = -713,         /**< @brief 电机过温 */
    ERR_MOTOR_DIR_ERROR     = -714,         /**< @brief 电机方向错误，如指令正转实际反转 */
    ERR_SERVO_FAULT         = -720,         /**< @brief 通用舵机故障 */
    ERR_SERVO_TIMEOUT       = -721,         /**< @brief 舵机响应超时，未到达目标角度 */
    ERR_SERVO_ANGLE_LIMIT   = -722,         /**< @brief [warning] 舵机角度触发机械/软件限位 */
    ERR_STEER_ANGLE_LIMIT   = -723,         /**< @brief [warning] 前轮转角触发最大转角限制 */

    /* ================= 存储：-800 ~ -899 ================= */
    ERR_STORAGE_FAULT       = -800,         /**< @brief 通用存储故障 */
    ERR_FLASH_FAULT         = -801,         /**< @brief Flash擦写失败或校验失败 */
    ERR_EEPROM_FAULT        = -802,         /**< @brief EEPROM读写失败 */
    ERR_PARAM_LOAD_FAILED   = -803,         /**< @brief 参数加载失败，将使用默认值 */
    ERR_PARAM_SAVE_FAILED   = -804,         /**< @brief 参数保存失败，掉电后不生效 */

    /* ================= 系统/调度：-900 ~ -999 ================= */
    ERR_SYSTEM_FAULT        = -900,         /**< @brief 通用系统故障 */
    ERR_ASSERT              = -901,         /**< @brief 断言触发 */
    ERR_WATCHDOG_RESET      = -902,         /**< @brief 看门狗复位，通常从上电标志读出 */
    ERR_DEADLINE_MISS       = -903,         /**< @brief 实时任务错过截止时间 */
    ERR_SCHEDULER_FAULT     = -904,         /**< @brief 调度器异常，如任务表损坏、优先级非法 */
    ERR_STACK_OVERFLOW      = -905,         /**< @brief 任务栈溢出 */

    /* ================= 应用/整车：-1000 ~ -1099 ================= */
    ERR_APP_FAULT           = -1000,        /**< @brief 通用应用层故障 */
    ERR_VEHICLE_NOT_READY   = -1001,        /**< @brief 整车未就绪，如标定未完成、执行器未使能 */
    ERR_VEHICLE_STATE_INVALID = -1002,      /**< @brief 整车状态非法，如急停中仍下发运动指令 */
    ERR_MOTION_FAULT        = -1003,        /**< @brief 运动状态句柄故障，如IMU解算失败 */
    ERR_MOTION_NOT_READY    = -1004,        /**< @brief 运动状态未就绪，如IMU尚未收敛 */
    ERR_ODOM_INVALID        = -1005,        /**< @brief 里程计数据非法，如速度与编码器差异过大 */
    ERR_AKERMANN_GEOM_INVALID = -1006,      /**< @brief 阿克曼几何参数非法，如轴距/轮距为0 */
    ERR_VEHICLE_SPEED_LIMIT = -1007,        /**< @brief [warning] 整车速度触发限幅 */
} err_code_t;
#endif