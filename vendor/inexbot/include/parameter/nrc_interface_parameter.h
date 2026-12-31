#ifndef INCLUDE_CPP_PARAMETER_NRC_INTERFACE_PARAMETER_H_
#define INCLUDE_CPP_PARAMETER_NRC_INTERFACE_PARAMETER_H_

#include <string>
#include <vector>

struct ToolParam
{
    double X;                   // X轴偏移方向
    double Y;                   // Y轴偏移方向
    double Z;                   // Z轴偏移方向
    double A;                   // 绕A轴旋转
    double B;                   // 绕B轴旋转
    double C;                   // 绕C轴旋转
    double payloadMass;         // 负载质量
    double payloadInertia;      // 负载惯性
    double payloadMassCenter_X; // 负载质心X
    double payloadMassCenter_Y; // 负载质心Y
    double payloadMassCenter_Z; // 负载质心Z
};

///< 单轴DH连杆参数，对应控制器配置中的 Link 数组元素
struct DhLinkParam
{
    double a{0};     ///< 连杆长度
    double alpha{0}; ///< 连杆扭转角
    double d{0};     ///< 连杆偏置
    double theta{0}; ///< 关节角偏置
};
struct RobotDHParam
{
    double L1{0};
    double L2{0};
    double L3{0};
    double L4{0};
    double L5{0};
    double L6{0};
    double L7{0};
    double L8{0};
    double L9{0};
    double L10{0};
    double L11{0};
    double L12{0};
    double L13{0};
    double L14{0};
    double L15{0};
    double L16{0};
    double L17{0};
    double L18{0};
    double L19{0};
    double L20{0};

    double Couple_Coe_1_2{0};
    double Couple_Coe_2_3{0};
    double Couple_Coe_3_2{0};
    double Couple_Coe_3_4{0};
    double Couple_Coe_4_5{0};
    double Couple_Coe_4_6{0};
    double Couple_Coe_5_6{0};

    double dynamicLimit_max{0};
    double dynamicLimit_min{0};

    double pitch{0};              // 螺距
    double sliding_lead_value{0}; // 滑动电动缸导程,酒槽机型用
    double uplift_lead_value{0};  // 顶升电动缸导程,酒槽机型用
    double spray_distance{0};     // 喷料距离,酒槽机型用

    double threeAxisDirection{0}; // 3轴方向
    double fiveAxisDirection{0};  // 五轴方向

    double twoAxisConversionRatio{0};
    double threeAxisConversionRatio{0};
    double amplificationRatio{0};

    double conversionratio_x{0};
    double conversionratio_y{0};
    double conversionratio_z{0};

    double conversionratio_J1{0}; // 1轴转换比 五轴混动
    double conversionratio_J2{0};
    double conversionratio_J3{0};

    int upsideDown{0};

    std::vector<DhLinkParam> links; ///< 机械臂完整DH参数，按轴顺序对应控制器配置中的 Link 数组
};

struct ServoMovePara
{
    bool clearBuffer;                         ///< 是否清除之前发送的，未开始插补计算的点位
    int targetMode;                           ///< 0-独立点 1-连续轨迹
    int sendMode;                             ///< 0-一次传输完全部轨迹 1-一次传输部分点位
    int runMode;                              ///< 0-接收完再运动 1-边接受边运动
    int sum;                                  ///< 总传输次数
    int count;                                ///< 当前是第几次
    int coord;                                ///< 0-关节 1-直角
    int extMove;                              ///< 0- 1-
    int size;                                 ///< 本次传输的点位数
    std::vector<std::vector<double>> pos;     ///< 二维数组，一维表示本次传输的点位数，二维长度为7，各个关节角度或笛卡尔坐标
    std::vector<std::vector<double>> axisvel; ///< 二维数组，一维表示本次传输的点位数，二维长度为7，各个轴的速度
    std::vector<std::vector<double>> axisacc; ///< 二维数组，一维表示本次传输的点位数，二维长度为7，各个轴的加速度
    std::vector<double> timeStamp;            ///< 长度为本次传输的点位数，表示到达该点位的时间，单位ms
};

struct ServoPointMovePara
{
    bool end;                             ///< 是否清除之前发送的，未开始插补计算的点位
    int sum;                              ///< 总共要发的帧数
    int count;                            ///< 当前为第几帧
    std::vector<std::vector<double>> pos; ///< 二维数组，一维表示本次传输的点位数，二维长度为12，各个关节角度  坐标：机器人（前7个）+ 外部轴（后5个）
};

struct RobotState
{
    int channel = 1;                   // 查询的通道，最多9个通道
    bool stop = false;                 // 为true时停止持续发送
    int mode = 0;                      // 0-查询只回复一次  1-查询持续回复
    int interval = 10;                 // 仅mode = 1时有效，回复时间范围 [10,60000] ms
    bool ioState = false;              // 查询IO
    int position = -1;                 // 0-关节坐标  1-直角坐标
    bool dataildmotionpos = false;     // 机械臂的运动点位
    bool programRunStatus = false;     // 运行状态
    bool servoStatus = false;          // 伺服状态
    bool operationMode = false;        // 操作模式，
    bool globalSpeed = false;          // 全局速度，
    bool syncPosition = false;         // 外部轴坐标
    int posSum = 1;                    // 当查询机械臂运动点位时，posNum为每帧数据回复的点位数目
    std::vector<std::string> ioPort;   // IO端口，可查询的最大数量不可大于IO实际个数 例子:[ “DI1”, “DI16”, “DO1”, “DO3”, “DO17”]
    std::vector<std::string> optional; // 查询运动点位返回的坐标类型  "ACS"-关节参数 "MCS"-直角参数 "time"-时间戳 "reset"-重置点位记录
};

struct RobotJointParam
{
    double reducRatio;      // 减速比
    int encoderResolution;  // 编码器位数
    double posSWLimit;      // 轴正限位
    double negSWLimit;      // 轴反限位
    double ratedRotSpeed;   // 电机额定正转速
    double ratedDeRotSpeed; // 电机额定反转速
    double maxRotSpeed;     // 电机最大正转速
    double maxDeRotSpeed;   // 电机最大反转速
    double ratedVel;        // 额定正速度
    double deRatedVel;      // 额定反速度
    double maxAcc;          // 最大加速度
    double maxDecel;        // 最大减速度
    int direction;          // 模型方向，1：正向，-1：反向
};

struct CollisionPara
{
    std::vector<double> collisionDetection_run;   ///< 数组，碰撞检测阈值（指令），第几位为第几轴的碰撞检测阈值，参数范围：1≤vector_collisionDetection_run≤10000
    std::vector<double> collisionDetection_teach; ///< 数组，碰撞检测阈值（点动），第几位为第几轴的碰撞检测阈值，参数范围：1≤vector_collisionDetection_teach≤10000
    double position_delay_time_ms_value{0.0};     ///<//指令位置响应时间，参数范围：0<position_delay_time_ms_value≤99
    double error_enable_time_ms_value{0.0};       ///< 误差允许时间，参数范围：0≤error_enable_time_ms_value≤99
    unsigned int axisum{6};                       ///< 机器人轴数，默认为六轴机器人
};

struct DragParam
{
    int drag_mode;               /// 拖动模式 0-自由拖动 1-位置拖动 2-姿态拖动
    double start_threshold_F;    /// 启动阈值F
    double start_threshold_M;    /// 启动阈值M
    double dragInPosMaxVel;      /// 笛卡尔空间线速度限制
    double dragInPosMaxAngleVel; /// 关节空间速度限制
    double drag_change_rate[6];  /// 变化率阈值[X, Y, Z, A, B, C]
    double drag_damper[6];       /// 阻尼系数[X, Y, Z, A, B, C]
    double drag_mass[6];         /// 质量系数[X, Y, Z, A, B, C]
};

struct SlaveServo
{
    int servo_num{0};            ///< EtherCAT从站编号，对应协议字段num
    int encoder_resolution{0};   ///< 编码器分辨率，对应协议字段encoder
    double reduction_ratio{1.0}; ///< 减速比，对应协议字段reducRatio
    int direction{1};            ///< 电机方向，1：正向，-1：反向
};

struct MasterAxis
{
    double allowable_error_synchronization{0.0}; ///< 主从同步允许误差
    std::vector<SlaveServo> slave_servos;        ///< 当前主轴的从动伺服列表
};

/**
 * @brief 从动轴配置
 * @note groups第一维在机器人轴接口中表示机器人，在外部轴接口中表示外部轴组；第二维表示主轴。
 */
struct DrivenAxisConfig
{
    std::vector<std::vector<MasterAxis>> groups;
};

struct IndependentAxisParam
{
    int axis_num;                                   /// 轴编号
    double angular_distance_conversion_ratio_value; /// 转换比
    bool is_track;                                  /// 是否是地轨 true:是 false:不是
    double encoder_bit_linedit_value;               /// 编码器位数
    double inverse_limit_value;                     /// 反限位
    double maximum_positive_speed_value;            /// 最大正转速 单位是倍率
    double maximum_reverse_speed_value;             /// 最大反转速 单位是倍率
    int motor_dir;                                  /// 电机方向 1：正 -1：负
    double positive_limit_value;                    /// 正限位
    double rated_positive_speed_value;              /// 额定正转速 rpm
    double rated_reverse_speed_value;               /// 额定反转速 rpm
    double reduction_ratio_value;                   /// 减速比
    double max_acc_value;                           /// 最大加速度 单位是速度的倍率
    double max_dec_value;                           /// 最大减速度 单位是速度的倍率
    int select_bind_servo;                          /// 选择需要绑定的伺服编号,新建时值为0
};
struct IndependentAxisRun
{
    int axis_num; /// 轴编号
    int vel;      // 速度
    int dir;      /// 方向 1：正 -1：负
    double acc;   /// 加速度
    double dec;   /// 减速度
};

// ============================================================
// 外部轴参数
// ============================================================
/// 外部轴组类型
enum class ExternalAxisGroupType : int
{
    NONE_ = 0,          ///< 无外部轴
    ROTARY_SINGLE_ = 1,  ///< 旋转单轴
    ROTARY_DOUBLE_ = 2,  ///< 旋转双轴
    LINEAR_SINGLE_ = 3,  ///< 直线单轴
    LINEAR_DOUBLE_ = 4,  ///< 直线双轴
    LINEAR_TRIPLE_ = 5   ///< 直线三轴
};

/**
 * @brief 单个外部轴组的配置
 */
struct ExternalAxisGroup
{
    int group_type{0};                ///< 组类型，见ExternalAxisGroupType。
    std::vector<int> servo_map;       ///< 伺服映射；查询3项，写入不足3项时补0。
    std::string note;                ///< 备注
};

/**
 * @brief 全部外部轴组的配置
 */
struct ExternalAxisGroups
{
    int sum{0};                                ///< 外部轴组数，范围[0,12]
    int servo_sum{0};                           ///< 伺服个数，仅查询应答返回，设置时忽略
    std::vector<ExternalAxisGroup> ext_group;   ///< 外部轴组列表，长度为 sum
};

/**
 * @brief 单个机器人与外部轴组的绑定关系
 */
struct ExternalGroupBinding
{
    int ext_group_sum{0};              ///< 该机器人绑定的外部轴组数量，范围[0,3]
    std::vector<int> ext_group_num;    ///< 全局组号列表；前ext_group_sum项有效[1,12]，其余填0。
    std::string note;                ///< 备注
};

/**
 * @brief 全部机器人的外部轴组绑定配置
 * @note binding 长度为机器人数量；设置时 sum 被忽略。
 */
struct ExternalGroupBindingConfig
{
    int sum{0};                                        ///< 机器人数量，仅查询应答返回，设置时忽略
    std::vector<ExternalGroupBinding> binding;         ///< 绑定配置列表
};

/**
 * @brief 单个外部轴的关节参数
 * @note 位置/速度单位：旋转轴为°、°/s，直线轴为mm、mm/s。
 */
struct ExternalAxisJointParam
{
    double reduc_ratio{0.0};          ///< 关节减速比，范围(0,1000]
    int encoder_resolution{0};        ///< 编码器位数，范围[1,100]
    double positive_limit{0.0};       ///< 正限位，写入范围[1,3000]；100000000表示不限位。
    double reverse_limit{0.0};        ///< 负限位，写入范围[-3000,-1]；100000000表示不限位。
    double rated_speed{0.0};          ///< 额定正向关节速度。
    double rated_reverse_speed{0.0};   ///< 额定反向关节速度。
    double rated_rpm{0.0};            ///< 电机额定正转速，范围[1,10000]rpm
    double rated_reverse_rpm{0.0};     ///< 电机额定反转速，范围[-10000,-1]rpm
    double max_rpm{0.0};              ///< 电机最大正转速倍率，相对额定转速，无量纲，范围[1,5]
    double max_reverse_rpm{0.0};       ///< 电机最大反转速倍率，相对额定反转速的带符号倍率，无量纲，范围[-5,-1]
    double max_acc{0.0};              ///< 关节最大加速度，范围[1,10000]
    double max_dec{0.0};              ///< 关节最大减速度，范围[-10000,-1]
    double max_jerk_acc{0.0};          ///< 最大加加速度，范围[1,20000]；加加速度插补方式下生效
    double max_jerk_dec{0.0};          ///< 最大减速度，范围[-20000,-1]；加加速度插补方式下生效
    double back_lash{0.0};            ///< 反向间隙，范围[0,10]。
    int direction{1};                ///< 模型方向，1 正方向，-1 负方向
};

/**
 * @brief 一个外部轴组的关节参数
 * @note 查询返回实际轴数；写入时 joint 长度须等于实际轴数。
 */
struct ExternalAxisJointParams
{
    int external_group_num{1};                     ///< 组号，从1开始，范围由 is_global_group 决定。
    bool is_global_group{false};                   ///< true取全局组号[1,12]；false取机器人内组号[1,3]。
    std::vector<ExternalAxisJointParam> joint;      ///< 组内各轴参数，按轴顺序排列。
};

/**
 * @brief 一个外部轴组的标定查询结果
 */
struct ExternalAxisCalibrationResult
{
    int sync_positioner_num{1};                             ///< 机器人内组号[1,3]。
    bool calibrate_result{false};                          ///< 旋转组为标定状态，直线组为协同开关。
    std::vector<std::vector<double>> result_array;         ///< 旋转组已标定时每行6项；未标定或直线组时为空
};

/**
 * @brief 地轨参数
 */
struct ExternalAxisTrackParam
{
    bool cooperation_enabled{false};          ///< 协同配置开关，不代表方向标定完成。
    std::vector<double> conversion_ratio;      ///< X/Y/Z转换比，长度3，单位mm/转。
    std::vector<int> track_map;                ///< 各地轨轴映射，长度3；0未使用，1/2/3为X/Y/Z。
};
// ============================================================
// 预插补参数（0x736C / 0x736D）
// ============================================================
// 预插补坐标系编号
enum PreInterpolationCoord
{
    kPreInterpolationCoordUnset = -1, // 未指定，按 ACS 处理
    kPreInterpolationCoordAcs = 0,    // 关节角，deg，长度 = 机器人轴数 R
    kPreInterpolationCoordMcs = 1,    // 基座直角，[x,y,z,rx,ry,rz]，mm + rad
    kPreInterpolationCoordPcs = 2,    // 工具直角（暂不支持，请用 MCS）
    kPreInterpolationCoordUcs = 3     // 用户直角，[x,y,z,rx,ry,rz]，mm + rad
};

struct PreInterpolationInstruct
{
    std::string type; // moveJ/moveL/moveC/moveCA/moveS 或 moveJEXT/moveLEXT/moveCEXT/moveSEXT
    // 目标点：ACS 为关节角 deg（长度 R）；MCS/UCS 为 [x,y,z,rx,ry,rz]（mm + rad，长度 mcsDimension）
    std::vector<double> position;
    std::vector<double> extPosition; // 变位机目标点，仅 *EXT 指令使用，长度 = 变位机轴数 P
    double velocity{0};              // 速度百分比 [1,100]
    double acceleration{0};          // 加速度百分比 [1,100]
    double deceleration{0};          // 减速度百分比 [1,100]
    int pl{0};                       // 平滑等级 [0,5]
    int coord{kPreInterpolationCoordUnset}; // 本条指令的坐标系，优先于请求级 coord
    int weaveCraftNo{0};             // 摆动工艺号 [0,99]，0 为不摆焊；仅 moveL / moveLEXT 支持
};

struct PreInterpolationParam
{
    int cycle{50};                         // 插补周期(ms)，必须 >= 50
    std::vector<double> originPosition;    // 起始位置，规则同 position
    std::vector<double> originExtPosition; // 变位机起始位置，长度 = P；无变位机时留空
    std::vector<PreInterpolationInstruct> instructList;
    int coord{kPreInterpolationCoordUnset};       // 请求级默认坐标系，不填按 ACS
    int originCoord{kPreInterpolationCoordUnset}; // originPosition 的坐标系，不填沿用 coord
    int outputCoord{kPreInterpolationCoordUnset}; // 输出点位坐标系，不填输出关节角
};

struct PreInterpolationResult
{
    std::string exception;                    // 成功为 successfully_calculated；失败为控制器错误描述
    std::vector<std::vector<double>> posList; // 点位序列，逐点变长，含义由 outputCoord 决定：
                                              //   ACS      -> 关节角 deg，长度 R
                                              //   MCS/UCS  -> 直角 mm + rad，长度 mcsDimension
                                              //   *EXT 点在末尾追加 P 个外部轴（直线 mm / 旋转 deg）
                                              // 同一批可能混排不同维度，需按 point.size() 逐点判断
};

#endif /* INCLUDE_API_NRC_INTERFACE_PARAMETER_H_ */
