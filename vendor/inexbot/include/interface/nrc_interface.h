#ifndef INCLUDE_CPP_INTERFACE_NRC_INTERFACE_H_
#define INCLUDE_CPP_INTERFACE_NRC_INTERFACE_H_

#include <string>
#include <vector>

#include "cpp/parameter/nrc_define.h"
#include "cpp/parameter/nrc_interface_parameter.h"

/**
 * @brief 获取库信息
 * @return 库版本相关信息
 */
EXPORT_API std::string get_library_version();

/**
 * @brief 连接控制器
 * @param ip 控制器ip,"192.168.1.13"
 * @param port 端口号,"6001"
 * @use 此函数是同步方式连接，因此函数会阻塞，直到返回连接结果。
 * @return -1-失败
 */
EXPORT_API SOCKETFD connect_robot(const std::string& ip, const std::string& port);
EXPORT_API SOCKETFD connect_robot_udp(const std::string& ip, const std::string& port);

/**
 * @brief 等待控制器初始化
 * @param fd        socket 句柄
 * @param timeoutMs 总等待时长，单位毫秒，必须 > 0，建议 >= 30000
 * @return SUCCESS 初始化完成；PARAM_ERR 参数不合法；TIMEOUT 超时；DISCONNECT 连接不存在
 */
EXPORT_API Result wait_controller_ready(SOCKETFD fd, int timeoutMs);

/**
 * @brief 断开控制器
 */
EXPORT_API Result disconnect_robot(SOCKETFD socketFd);

/**
 * @brief 获得控制器连接状态
 */
EXPORT_API Result get_connection_status(SOCKETFD socketFd);

/**
 * @brief 设置是否打开断开后自动重连功能 默认关闭
 * @param reconnect true 打开
 */
EXPORT_API Result set_reconnect(SOCKETFD socketFd, bool reconnect);

/**
 * @brief 设置重连后的回调函数
 * @param fun 指向回调函数的指针。重连成功后会被调用
 */
EXPORT_API Result set_reconnect_callback(SOCKETFD socketFd, void (*function)());

/**
 * @brief 向控制器发送一个消息
 * @param messageId 消息id
 * @param message 消息内容
 */
EXPORT_API Result send_message(SOCKETFD socketFd, int messageID, const std::string& message);

/**
 * @brief 当收到控制器消息时，触发设置的回调函数，callback内不能做耗时操作，或阻塞。
 * @param callback(SOCKETFD socketFd,int messageID,std::string message) 收到的消息id，以及消息内容
 */
EXPORT_API Result recv_message(SOCKETFD socketFd, void (*callback)(int messageID, const char* message));

/**
 * @brief 设置伺服命令字
 * @param axisNum 机器人的轴编号
 * @param index 命令字编码
 * @param subindex 命令字子编码
 * @param value 要设置进去的值
 * @param size 命令字对应的值的字节数
 */
EXPORT_API Result set_axis_sdo(SOCKETFD socketFd, int axisNum, unsigned int index, unsigned int subindex, int cmdvalue, unsigned int size);
/**
 * @brief 设置所有机器人轴的从动轴配置
 * @note 配置按完整数组覆盖发送，groups第一维为机器人，第二维为机器人主轴。
 */
EXPORT_API Result set_robot_driven_axis_config(SOCKETFD socketFd, const DrivenAxisConfig& config);

/**
 * @brief 查询所有机器人轴的从动轴配置
 */
EXPORT_API Result get_robot_driven_axis_config(SOCKETFD socketFd, DrivenAxisConfig& config);

/**
 * @brief 设置所有外部轴的从动轴配置
 * @note 配置按完整数组覆盖发送，groups第一维为外部轴组，第二维为外部主轴。
 */
EXPORT_API Result set_external_driven_axis_config(SOCKETFD socketFd, const DrivenAxisConfig& config);

/**
 * @brief 查询所有外部轴的从动轴配置
 */
EXPORT_API Result get_external_driven_axis_config(SOCKETFD socketFd, DrivenAxisConfig& config);

// 不带 _robot 的接口使用机器人 1；带 _robot 的使用传入编号。
// 标定与地轨查询按控制器当前机器人执行，须先使当前机器人与目标编号一致。
// 查询失败时不修改输出；同步查询勿在接收回调中调用。
/**
 * @brief 查询全部外部轴组配置
 * @param groups 输出：组数、伺服个数，以及各组类型、伺服映射与备注
 */
EXPORT_API Result get_external_axis_groups(SOCKETFD socketFd, ExternalAxisGroups& groups);

/**
 * @brief 设置外部轴组配置
 * @param groups 组数与各组配置，ext_group 长度须等于 sum
 * @note SUCCESS 仅表示发送成功，生效需回读确认。
 */
EXPORT_API Result set_external_axis_groups(SOCKETFD socketFd, const ExternalAxisGroups& groups);

/**
 * @brief 查询各机器人绑定的外部轴组
 * @param config 输出：机器人数量，以及每个机器人绑定的外部轴组
 */
EXPORT_API Result get_external_group_binding(SOCKETFD socketFd, ExternalGroupBindingConfig& config);

/**
 * @brief 设置各机器人绑定的外部轴组
 * @param config binding 长度须等于机器人数量
 * @note SUCCESS 仅表示发送成功，生效需回读确认。
 */
EXPORT_API Result set_external_group_binding(SOCKETFD socketFd, const ExternalGroupBindingConfig& config);

/**
 * @brief 查询外部轴组的关节参数
 * @param params 输入组号与编号范围，输出该组各轴关节参数
 * @note 缺失字段读0，不代表有效参数。
 */
EXPORT_API Result get_external_axis_joint_param(SOCKETFD socketFd, ExternalAxisJointParams& params);
EXPORT_API Result get_external_axis_joint_param_robot(SOCKETFD socketFd, int robotNum, ExternalAxisJointParams& params);

/**
 * @brief 设置指定外部轴组的关节参数
 * @param params 组号、是否本体外设备，以及该组各轴的关节参数；joint 长度须等于该组实际轴数
 * @note SUCCESS 仅表示发送成功，生效需回读确认。
 */
EXPORT_API Result set_external_axis_joint_param(SOCKETFD socketFd, const ExternalAxisJointParams& params);
EXPORT_API Result set_external_axis_joint_param_robot(
    SOCKETFD socketFd, int robotNum, const ExternalAxisJointParams& params);

/**
 * @brief 按外轴组类型查询标定或地轨协同状态
 * @param sync_positioner_num 机器人内组号[1,3]，按绑定顺序编号，不是全局组号
 * @param result 旋转组返回标定状态与结果数组；直线组返回协同开关，结果数组为空。
 */
EXPORT_API Result get_external_axis_calibration_result(
    SOCKETFD socketFd, int sync_positioner_num, ExternalAxisCalibrationResult& result);

/**
 * @brief 按外轴组类型查询标定或协同状态
 * @param robot_num 机器人编号[1,4]
 * @param sync_positioner_num 机器人内组号[1,3]
 * @param result 旋转组返回标定状态与结果数组；直线组返回协同开关，结果数组为空。
 */
EXPORT_API Result get_external_axis_calibration_result_robot(
    SOCKETFD socket_fd, int robot_num, int sync_positioner_num, ExternalAxisCalibrationResult& result);

/**
 * @brief 读取地轨参数
 * @param params 输出协同开关、转换比和轴方向映射。
 */
EXPORT_API Result get_external_axis_track_param(SOCKETFD socket_fd, ExternalAxisTrackParam& params);

/**
 * @brief 读取地轨参数
 * @param robot_num 机器人编号[1,4]
 * @param params 输出协同开关、转换比和轴方向映射。
 */
EXPORT_API Result get_external_axis_track_param_robot(
    SOCKETFD socket_fd, int robot_num, ExternalAxisTrackParam& params);

/**
 * @brief 读取地轨轴方向标定向量
 * @param axis_num 地轨内轴号[1,3]，须为已配置轴；不是外部轴组号或伺服号
 * @param direction_ratio 输出X、Y、Z三个方向分量。
 */
EXPORT_API Result get_external_axis_track_direction(
    SOCKETFD socket_fd, int axis_num, std::vector<double>& direction_ratio);

/**
 * @brief 读取地轨轴方向标定向量
 * @param robot_num 机器人编号[1,4]
 * @param axis_num 地轨内轴号[1,3]，须为已配置轴
 * @param direction_ratio 输出X、Y、Z三个方向分量。
 */
EXPORT_API Result get_external_axis_track_direction_robot(
    SOCKETFD socket_fd, int robot_num, int axis_num, std::vector<double>& direction_ratio);

/**
 * @brief 设置接收错误或警告信息的回调函数。
 * @param fun 指向回调函数的指针。该回调函数在接收到错误或警告信息时被调用。
 * @note 回调函数由用户实现，用于处理接收到的错误信息。
 */
EXPORT_API Result set_receive_error_or_warnning_message_callback(SOCKETFD socketFd, void (*function)(int messageType, const char* message, int messageCode));

/**
 * @brief 设置多机器人并行模式
 * @param open true false
 */
EXPORT_API Result set_robots_parallel(SOCKETFD socketFd, bool open);

/**
 * @brief 伺服清错
 * @note 出错前如果时伺服运行状态，清错后需要手动进行下电操作，释放控制器的占用状态才可以继续上电（清错后不能直接上电，先下电再上电）
 */
EXPORT_API Result clear_error(SOCKETFD socketFd);
EXPORT_API Result clear_error_robot(SOCKETFD socketFd, int robotNum);

/**
 * @brief 设置伺服状态
 * @param 0 停止 1 就绪
 * @warning 设置伺服就绪应该先确保系统没有错误 clear_servo_error(SOCKETFD socketFd)
 * 该函数只有伺服状态为0（停止状态）或1（就绪状态）时调用生效，伺服状态为2（报警状态）或3（运行状态）时不能直接设置伺服状态
 */
EXPORT_API Result set_servo_state(SOCKETFD socketFd, int state);
EXPORT_API Result set_servo_state_robot(SOCKETFD socketFd, int robotNum, int state);

/**
 * @brief 获取伺服状态
 * @param status 接收获取结果 0：停止状态 1：就绪状态 2：报警状态 3：运行状态
 */
EXPORT_API Result get_servo_state(SOCKETFD socketFd, int& status);
EXPORT_API Result get_servo_state_robot(SOCKETFD socketFd, int robotNum, int& status);

/**
 * @brief 机器人上电
 * @attention 调用该函数之前需要先调用set_servo_state(SOCKETFD socketFd,1)将伺服设置为1（就绪状态）
 * 			,机器人上电成功后调用 get_servo_state(SOCKETFD socketFd)为3伺服运行状态
 * @return 机器人当前伺服状态servoStatus
 * 该函数只有伺服状态为1（就绪状态）时调用生效
 */
EXPORT_API Result set_servo_poweron(SOCKETFD socketFd);
EXPORT_API Result set_servo_poweron_robot(SOCKETFD socketFd, int robotNum);

/**
 * @brief 机器人下电
 * @attention 机器人下电成功后调用 get_servo_state(SOCKETFD socketFd)为1伺服就绪状态
 * @return 机器人当前伺服状态servoStatus
 * 该函数只有伺服状态为3（运行状态）时调用生效
 */
EXPORT_API Result set_servo_poweroff(SOCKETFD socketFd);
EXPORT_API Result set_servo_poweroff_robot(SOCKETFD socketFd, int robotNum);

/**
 * @brief 获取机器人当前位置
 * @param coord 入参 指定需要查询的坐标的坐标系；0=关节 1=直角 2=工具 3=用户 4=电机
 * @param pos 出参 存储返回结果点位的容器，长度7
 */
EXPORT_API Result get_current_position(SOCKETFD socketFd, int coord, std::vector<double>& pos);
EXPORT_API Result get_current_position_robot(SOCKETFD socketFd, int robotNum, int coord, std::vector<double>& pos);

/**
 * @brief 获取机器人当前所有关节点的直角坐标(2403版本专用)
 * @param axisNum 指定需要查询的关节
 * @param pos 存储返回结果点位的容器，长度7
 */
EXPORT_API Result get_joint_position(SOCKETFD socketFd, int axisNum, std::vector<double>& pos);
EXPORT_API Result get_joint_position_robot(SOCKETFD socketFd, int robotNum, int axisNum, std::vector<double>& pos);

/**
 * @brief 获取机器人外部轴当前位置
 * @param pos 点位数组，长度5
 */
EXPORT_API Result get_current_extra_position(SOCKETFD socketFd, std::vector<double>& pos);
EXPORT_API Result get_current_extra_position_robot(SOCKETFD socketFd, int robotNum, std::vector<double>& pos);

/**
 * @brief 获取机器人和外部轴的当前位置
 * @param pos 点位数组，长度由控制器实际配置决定（至少 7 个本体轴，其后为实配外部轴）；
 *            本体按 coord 指定坐标系，外部轴中地轨为长度、其余为角度
 * @param coord 指定需要查询的坐标的坐标系
 */
EXPORT_API Result get_current_positon_and_extra_position(SOCKETFD socketFd, int coord, std::vector<double>& pos);
EXPORT_API Result get_current_positon_and_extra_position_robot(SOCKETFD socketFd, int robotNum, int coord, std::vector<double>& pos);

/**
 * @brief 获取4轴sacra机器人的形态
 * @param configuration 1-左手 2-右手
 */
EXPORT_API Result get_robot_configuration(SOCKETFD socketFd, int& configuration);
EXPORT_API Result get_robot_configuration_robot(SOCKETFD socketFd, int robotNum, int& configuration);

/**
 * @brief 获取程序运行状态
 * @param status 程序运行状态
 *  - 0 停止
 *  - 1 暂停
 *  - 2 运行
 */
EXPORT_API Result get_robot_running_state(SOCKETFD socketFd, int& status);
EXPORT_API Result get_robot_running_state_robot(SOCKETFD socketFd, int robotNum, int& status);

/**
 * @brief 设置当前模式的速度 有三种模式 示教模式，运行模式，远程模式
 * @param speed 速度，参数范围：0<speed≤100
 */
EXPORT_API Result set_speed(SOCKETFD socketFd, int speed);
EXPORT_API Result set_speed_robot(SOCKETFD socketFd, int robotNum, int speed);

/**
 * @brief 设置机器人微动速度
 * @param speed 速度，参数范围：0<speed≤100
 * @param type 微动类型 1：关节微动 2：笛卡尔微动
 * @param dotSpeed 微动速度，关节微动单位：度，笛卡尔微动单位：mm
 */
EXPORT_API Result set_mocro_dot_speed(SOCKETFD socketFd, int speed, int type, double dotSpeed);
EXPORT_API Result set_mocro_dot_speed_robot(SOCKETFD socketFd, int robotNum, int speed, int type, double dotSpeed);

/**
 * @brief 获得当前模式的速度 有三种模式 示教模式，运行模式，远程模式
 * @param speed 速度，参数范围：0<speed≤100
 */
EXPORT_API Result get_speed(SOCKETFD socketFd, int& speed);
EXPORT_API Result get_speed_robot(SOCKETFD socketFd, int robotNum, int& speed);

/**
 * @brief 设置机器人当前坐标系
 * @param coord 坐标系 0：关节 1：直角 2：工具 3：用户
 */
EXPORT_API Result set_current_coord(SOCKETFD socketFd, int coord);
EXPORT_API Result set_current_coord_robot(SOCKETFD socketFd, int robotNum, int coord);

/**
 * @brief 获取机器人当前坐标系
 * @param coord 坐标系 0：关节 1：直角 2：工具 3：用户
 */
EXPORT_API Result get_current_coord(SOCKETFD socketFd, int& coord);
EXPORT_API Result get_current_coord_robot(SOCKETFD socketFd, int robotNum, int& coord);

/**
 * @brief 设置机器人当前模式
 * @param mode 模式 0：示教 1：远程 2：运行
 */
EXPORT_API Result set_current_mode(SOCKETFD socketFd, int mode);
EXPORT_API Result set_current_mode_robot(SOCKETFD socketFd, int robotNum, int mode);

/**
 * @brief 获取机器人当前模式
 * @param mode 当前模式 0：示教 1：远程 2：运行
 */
EXPORT_API Result get_current_mode(SOCKETFD socketFd, int& mode);
EXPORT_API Result get_current_mode_robot(SOCKETFD socketFd, int robotNum, int& mode);

/**
 * @brief 获取机器人类型
 * @param type  1-六轴串联多关节  2-四轴scara  3-四轴码垛  4-四轴串联多关节  5-单轴  6-五轴串联多关节  7-六轴协作  8-二轴scara  9-三轴scara  10-三轴直角
 * 				11-三轴异性  12-七轴串联多关节  13-scara异性一  14-四轴码垛丝杆
 */
EXPORT_API Result get_robot_type(SOCKETFD socketFd, int& type);
EXPORT_API Result get_robot_type_robot(SOCKETFD socketFd, int robotNum, int& type);

/**
 * @brief 设置示教模式类型
 * @param type 0 点动 1 拖拽
 */
EXPORT_API Result set_teach_type(SOCKETFD socketFd, int type);
EXPORT_API Result set_teach_type_robot(SOCKETFD socketFd, int robotNum, int type);

/**
 * @brief 获取示教模式下是何种类型
 * @param type 0 点动 1 拖拽
 */
EXPORT_API Result get_teach_type(SOCKETFD socketFd, int& type);
EXPORT_API Result get_teach_type_robot(SOCKETFD socketFd, int robotNum, int& type);

/**
 * @brief 获取点位是否可达
 * @param pos 目标点位坐标数据，容器长度为14 [0]坐标系 0：关节 1：直角 2：工具 3：用户  [1]:0 角度制 1弧度制 [2]形态 [3]工具手坐标序号 [4]用户坐标序号 [5][6] 备用 [7-13] 点位信息
 * @param movetype 两种移动方式 "MOVJ"和"MOVL"
 * @param result 点位是否可达结果
 */
EXPORT_API Result get_pos_reachable(SOCKETFD socketFd, std::vector<double> pos, std::string movetype, bool& result);
EXPORT_API Result get_pos_reachable_robot(SOCKETFD socketFd, int robotNum, std::vector<double> pos, std::string movetype, bool& result);

//=====================================工具手相关=================================================
/**
 * @brief 设置工具手编号
 * @param toolNum 工具手编号
 */
EXPORT_API Result set_tool_hand_number(SOCKETFD socketFd, int toolNum);
EXPORT_API Result set_tool_hand_number_robot(SOCKETFD socketFd, int robotNum, int toolNum);

/**
 * @brief 获取当前使用的工具手编号
 * @param toolNum 工具手编号
 */
EXPORT_API Result get_tool_hand_number(SOCKETFD socketFd, int& toolNum);
EXPORT_API Result get_tool_hand_number_robot(SOCKETFD socketFd, int robotNum, int& toolNum);

/**
 * @brief 设置工具手参数
 * @param toolNum 工具手编号
 * @param toolParam 要修改的参数 长度6 X轴偏移量 Y轴偏移量 Z轴偏移量 绕A轴旋转量 绕B轴旋转量 绕C轴旋转量
 */
EXPORT_API Result set_tool_hand_param(SOCKETFD socketFd, int toolNum, ToolParam param);
EXPORT_API Result set_tool_hand_param_robot(SOCKETFD socketFd, int robotNum, int toolNum, ToolParam param);

/**
 * @brief 获取当前工具手参数
 * @param toolNum 工具手编号
 */
EXPORT_API Result get_tool_hand_param(SOCKETFD socketFd, int toolNum, ToolParam& param);
EXPORT_API Result get_tool_hand_param_robot(SOCKETFD socketFd, int robotNum, int toolNum, ToolParam& param);

/**
 * @brief 2点标定/20点标定当前选择工具手 2/20点标定前使用 set_tool_hand_number 选择需要标定的工具手
 * @param point 标定点 1,2
 */
EXPORT_API Result tool_hand_2_or_20_point_calibrate(SOCKETFD socketFd, int point);
EXPORT_API Result tool_hand_2_or_20_point_calibrate_robot(SOCKETFD socketFd, int robotNum, int point);

/**
 * @brief 2点标定/20点标定 计算
 * @param noCalZero /true：校准⼯具尺⼨+姿态，不校准零点，false：其它情况，校准零点
 */
EXPORT_API Result tool_hand_2_or_20_point_calibrate_caculate(SOCKETFD socketFd, int calNum = 1, bool noCalZero = false);
EXPORT_API Result tool_hand_2_or_20_point_calibrate_caculate_robot(SOCKETFD socketFd, int robotNum, int calNum = 1, bool noCalZero = false);

/**
 * @brief 清除标定点
 * @param pointNum 清除工具手编号 1-20
 */
EXPORT_API Result tool_hand_2_or_20_point_calibrate_clear(SOCKETFD socketFd, int pointNum);
EXPORT_API Result tool_hand_2_or_20_point_calibrate_clear_robot(SOCKETFD socketFd, int robotNum, int pointNum);

/**
 * @brief 7点标定当前选择工具手 2/20点标定前使用 set_tool_hand_number 选择需要标定的工具手
 * @param point 标定点 1-7
 * @param toolNum 工具手
 */
EXPORT_API Result tool_hand_7_point_calibrate(SOCKETFD socketFd, int point, int toolNum);
EXPORT_API Result tool_hand_7_point_calibrate_robot(SOCKETFD socketFd, int robotNum, int point, int toolNum);

/**
 * @brief 7点标定 计算
 * @param toolNum 工具手编号
 * @param calibrationPointNum 标定点数量
 */
EXPORT_API Result tool_hand_7_point_calibrate_caculate(SOCKETFD socketFd, int toolNum, int calibrationPointNum = 7);
EXPORT_API Result tool_hand_7_point_calibrate_caculate_robot(SOCKETFD socketFd, int robotNum, int toolNum, int calibrationPointNum = 7);

/**
 * @brief 清除标定点
 * @param pointNum 清除标定点 1-7
 * @param toolNum 工具手编号
 */
EXPORT_API Result tool_hand_7_point_calibrate_clear(SOCKETFD socketFd, int pointNum, int toolNum);
EXPORT_API Result tool_hand_7_point_calibrate_clear_robot(SOCKETFD socketFd, int robotNum, int pointNum, int toolNum);

//======================================================================================
/**
 * @brief 设置用户坐标编号
 * @param userNum 用户坐标编号
 */
EXPORT_API Result set_user_coord_number(SOCKETFD socketFd, int userNum);
EXPORT_API Result set_user_coord_number_robot(SOCKETFD socketFd, int robotNum, int userNum);

/**
 * @brief 获取当前使用的用户坐标编号
 * @userNum 用户坐标编号
 */
EXPORT_API Result get_user_coord_number(SOCKETFD socketFd, int& userNum);
EXPORT_API Result get_user_coord_number_robot(SOCKETFD socketFd, int robotNum, int& userNum);

/**
 * @brief 获取当前使用的用户坐标的参数
 * @param userNum 用户坐标编号
 * @param pos 用户坐标参数
 */
EXPORT_API Result get_user_coord_para(SOCKETFD socketFd, int userNum, std::vector<double>& pos);
EXPORT_API Result get_user_coord_para_robot(SOCKETFD socketFd, int robotNum, int userNum, std::vector<double>& pos);

/**
 * @brief 标定用户坐标
 * @param userNum 用户坐标编号
 * @param pos 坐标数据
 */
EXPORT_API Result set_user_coordinate_data(SOCKETFD socketFd, int userNum, std::vector<double> pos);
EXPORT_API Result set_user_coordinate_data_robot(SOCKETFD socketFd, int robotNum, int userNum, std::vector<double> pos);

/**
 * @brief 标定OXY
 * @param userNum 用户坐标编号
 * @param xyo 值 'X' 'Y' 'O'
 */
EXPORT_API Result calibration_oxy(SOCKETFD socketFd, int userNum, std::string xyo);
EXPORT_API Result calibration_oxy_robot(SOCKETFD socketFd, int robotNum, int userNum, std::string xyo);

/**
 * @brief 计算坐标
 * @param userNum 用户坐标编号
 */
EXPORT_API Result calculate_user_coordinate(SOCKETFD socketFd, int userNumber);
EXPORT_API Result calculate_user_coordinate_robot(SOCKETFD socketFd, int robotNum, int userNum);

//==============================================================================
/**
 * @brief 设置全局GP点位
 * @param posName 需要修改全局位置名 例如 "GP0001"
 * @param posInfo[14] [0]坐标系 0：关节 1：直角 2：工具 3：用户  [1]:0 角度制 1弧度制 [2]形态 [3]工具手坐标序号 [4]用户坐标序号 [5][6] 备用 [7-13] 点位信息
 */
EXPORT_API Result set_global_position(SOCKETFD socketFd, std::string posName, std::vector<double> posInfo);
EXPORT_API Result set_global_position_robot(SOCKETFD socketFd, int robotNum, std::string posName, std::vector<double> posInfo);

/**
 * @brief 查询全局GP点位
 * @param posName 全局位置名 例如 "GP0001"
 * @param pos 全局点位数组 长度14 前7位为点位的坐标、姿态等信息，后7位为机器人位置
 */
EXPORT_API Result get_global_position(SOCKETFD socketFd, std::string posName, std::vector<double>& pos);
EXPORT_API Result get_global_position_robot(SOCKETFD socketFd, int robotNum, std::string posName, std::vector<double>& pos);

/**
 * @brief 设置全局GE点位
 * @param posName 需要修改全局位置名 例如 "GE0001"
 * @param posInfo[21] [0]坐标系 0：关节 1：直角 2：工具 3：用户  [1]:0 角度制 1弧度制 [2]形态 [3]工具手坐标序号 [4]用户坐标序号 [5][6] 备用
 *                  [7-13] 机器人本体点位信息  [14-20]  外部轴点位信息
 */
EXPORT_API Result set_global_sync_position(SOCKETFD socketFd, const std::string& posName, std::vector<double> posInfo);
EXPORT_API Result set_global_sync_position_robot(SOCKETFD socketFd, int robotNum, const std::string& posName, std::vector<double> posInfo);

/**
 * @brief 查询全局GE点位
 * @param posName 全局位置名 例如 "GE0001"
 * @param pos 全局点位数组 长度21 前7位为点位的坐标、姿态等信息，中间7位为机器人位置 后7位为外部轴位置
 */
EXPORT_API Result get_global_sync_position(SOCKETFD socketFd, const std::string& posName, std::vector<double>& pos);
EXPORT_API Result get_global_sync_position_robot(SOCKETFD socketFd, int robotNum, const std::string& posName, std::vector<double>& pos);

/**
 * @brief 设置全局变量
 * @param varName 全局变量名 例如 "GI001" "GD001" "GB001"
 * @param varValue 变量值
 */
EXPORT_API Result set_global_variant(SOCKETFD socketFd, const std::string& varName, double varValue);
EXPORT_API Result set_global_variant_robot(SOCKETFD socketFd, int robotNum, const std::string& varName, double varValue);

/**
 * @brief 查询全局变量
 * @param varName 全局变量名 例如 "GI001" "GD001" "GB001"
 */
EXPORT_API Result get_global_variant(SOCKETFD socketFd, const std::string& varName, double& vaule);
EXPORT_API Result get_global_variant_robot(SOCKETFD socketFd, int robotNum, const std::string& varName, double& vaule);

/**
 * @brief 设置全局字符型变量
 * @param varName 全局变量名 例如 "GS001"
 * @param varValue 变量值
 */
EXPORT_API Result set_global_string(SOCKETFD socketFd, const std::string& varName, const std::string& varValue);
EXPORT_API Result set_global_string_robot(SOCKETFD socketFd, int robotNum, const std::string& varName, const std::string& varValue);

/**
 * @brief 查询全局字符型变量
 * @param varName 全局变量名 例如 "GS001"
 */
EXPORT_API Result get_global_string(SOCKETFD socketFd, const std::string& varName, std::string& vaule);
EXPORT_API Result get_global_string_robot(SOCKETFD socketFd, int robotNum, const std::string& varName, std::string& vaule);

/**
 * @brief 设置零点位置
 * @param axis 轴号
 * @return
 */
EXPORT_API Result set_axis_zero_position(SOCKETFD socketFd, int axis);
EXPORT_API Result set_axis_zero_position_robot(SOCKETFD socketFd, int robotNum, int axis);

/**
 * @brief 设置外部轴零点位置
 * @param axis 轴号
 * @return
 */
EXPORT_API Result set_sync_axis_zero_position(SOCKETFD socketFd, int axis);
EXPORT_API Result set_sync_axis_zero_position_robot(SOCKETFD socketFd, int robotNum, int axis);

/**
 * @brief 设置零点偏移
 * @param axis 需要偏移的轴数
 * @param shift 偏移量 -360° < shift < 360°
 */
EXPORT_API Result set_zero_pos_deviation(SOCKETFD socketFd, int axis, double shift);
EXPORT_API Result set_zero_pos_deviation_robot(SOCKETFD socketFd, int robotNum, int axis, double shift);

/**
 * @brief 获取单圈值
 * @param single_cycle 储存单圈值数组 长度7
 */
EXPORT_API Result get_single_cycle(SOCKETFD socketFd, std::vector<double>& single_cycle);
EXPORT_API Result get_single_cycle_robot(SOCKETFD socketFd, int robotNum, std::vector<double>& single_cycle);

/**
 * @brief 查询4点标定
 * @param result
 */
EXPORT_API Result get_four_point(SOCKETFD socketFd, std::vector<double>& result);
EXPORT_API Result get_four_point_robot(SOCKETFD socketFd, int robotNum, std::vector<double>& result);

/**
 * @brief 进行4点标记
 * @param point 标记点位编号 取值范围 0 - 3
 * @param status 标记状态 0：取消标记 1：标记
 */
EXPORT_API Result set_four_point_mark(SOCKETFD socketFd, int point, int status);
EXPORT_API Result set_four_point_mark_robot(SOCKETFD socketFd, int robotNum, int point, int status);

/**
 * @brief 4点标定计算
 * @param L1
 * @param L2
 * @param result
 */
EXPORT_API Result four_point_calculation(SOCKETFD socketFd, double L1, double L2, std::vector<double>& result);
EXPORT_API Result four_point_calculation_robot(SOCKETFD socketFd, int robotNum, double L1, double L2, std::vector<double>& result);

/**
 * @brief 将4点标定计算的结果写入机器人DH参数
 * @param 写入是否成功：成功/失败（1/0）
 * @return
 */
EXPORT_API Result set_result_for_DH(SOCKETFD socketFd, int& apply);
EXPORT_API Result set_result_for_DH_robot(SOCKETFD socketFd, int robotNum, int& apply);

/**
 * @brief 原坐标值转换为其他坐标值(点位精确到小数点后四位)
 * @param originCoord 原坐标系    0 1 2 3 关节 直角 工具 用户
 * @param originPos 要进行转换的坐标值 [0,1,2,3,4,5,6]
 *        关节取值范围    0-6[-10000,10000]
 *        直角取值范围    0-2[-10000,10000] 3-6[-3.1416,3.1416]rad
 *        工具取值范围    0-2[-10000,10000] 3-6[-3.1416,3.1416]rad
 *        用户取值范围    0-2[-10000,10000] 3-6[-3.1416,3.1416]rad
 * @param targetCoord 目标坐标系  0 1 2 3 关节 直角 工具 用户
 * @param targetPos 转换后的坐标系
 * @param form 形态
 * @param reference_pos 参考点
 */
EXPORT_API Result get_origin_coord_to_target_coord(SOCKETFD socketFd, int originCoord, std::vector<double> originPos, int targetCoord, std::vector<double>& targetPos, int form, std::vector<double>& reference_pos);
EXPORT_API Result get_origin_coord_to_target_coord_robot(SOCKETFD socketFd, int robotNum, int originCoord, std::vector<double> originPos, int targetCoord, std::vector<double>& targetPos, int form, std::vector<double>& reference_pos);

/**
 * @brief 切换当前机器人
 * @param robot 切换到的机器人
 */
EXPORT_API Result set_robot_switch(SOCKETFD socketFd, int robot);

/**
 * @brief 获取当前机器人
 * @param robot 当前机器人
 * @note 超时后须新建连接再查；不要在接收回调中同步调用。
 */
EXPORT_API Result get_robot_switch(SOCKETFD socketFd, int& robot);

/**
 * @brief 设置当前机器人DH参数
 * @param param 结构体参数
 */
EXPORT_API Result set_robot_dh_param(SOCKETFD socketFd, const RobotDHParam& param);
EXPORT_API Result set_robot_dh_param_robot(SOCKETFD socketFd, int robotNum, const RobotDHParam& param);
/**
 * @brief 获取当前机器人DH参数
 * @param param 结构体参数
 */
EXPORT_API Result get_robot_dh_param(SOCKETFD socketFd, RobotDHParam& param);
EXPORT_API Result get_robot_dh_param_robot(SOCKETFD socketFd, int robotNum, RobotDHParam& param);

/**
 * @brief 设置当前机器人关节参数
 * @param id 关节参数[1,6]
 * @param param 结构体参数
 */
EXPORT_API Result set_robot_joint_param(SOCKETFD socketFd, int id, RobotJointParam& param);
EXPORT_API Result set_robot_joint_param_robot(SOCKETFD socketFd, int robotNum, int id, RobotJointParam& param);

/**
 * @brief 获取当前机器人关节参数
 * @param id 关节参数[1,6]
 * @param param 结构体参数
 */
EXPORT_API Result get_robot_joint_param(SOCKETFD socketFd, int id, RobotJointParam& param);
EXPORT_API Result get_robot_joint_param_robot(SOCKETFD socketFd, int robotNum, int id, RobotJointParam& param);

/**
 * @brief 获取控制器序列号ID
 * @param id 返回控制器序列号ID
 */
EXPORT_API Result get_controller_id(SOCKETFD socketFd, char* id);
EXPORT_API Result get_controller_id_robot(SOCKETFD socketFd, int robotNum, char* id);

/**
 * @brief 获取控制器序列号ID
 * @param id 返回控制器序列号ID
 */
EXPORT_API Result get_controller_id_csharp(SOCKETFD socketFd, std::vector<char>& id);
EXPORT_API Result get_controller_id_csharp_robot(SOCKETFD socketFd, int robotNum, std::vector<char>& id);

/**
 * @brief 获取当前电机扭矩
 * @param motorTorque 机器人扭矩 长度7 单位[%]
 * @param motorTorqueSync 外部轴扭矩 长度5 单位[%]
 */
EXPORT_API Result get_current_motor_torque(SOCKETFD socketFd, std::vector<int>& motorTorque, std::vector<int>& motorTorqueSync);
EXPORT_API Result get_current_motor_torque_robot(SOCKETFD socketFd, int robotNum, std::vector<int>& motorTorque, std::vector<int>& motorTorqueSync);

/**
 * @brief 获取机器人轴和外部轴的主、从动电机扭矩
 * @param motorTorqueSlave 机器人轴电机扭矩，7行4列，列0为主电机，列1-3为从动电机，单位[%]
 * @param motorTorqueSyncSlave 外部轴电机扭矩，5行4列，列0为主电机，列1-3为从动电机，单位[%]
 */
EXPORT_API Result get_current_motor_torque_slave(SOCKETFD socketFd, std::vector<std::vector<int>>& motorTorqueSlave, std::vector<std::vector<int>>& motorTorqueSyncSlave);
EXPORT_API Result get_current_motor_torque_slave_robot(SOCKETFD socketFd, int robotNum, std::vector<std::vector<int>>& motorTorqueSlave, std::vector<std::vector<int>>& motorTorqueSyncSlave);

/**
 * @brief 获取当前电机独立轴扭矩
 * @param motorTorqueIndependent 机器人独立轴扭矩 长度50 单位[%]
 */
EXPORT_API Result get_current_motor_torque_independent(SOCKETFD socketFd, std::vector<int>& motorTorqueIndependent);
EXPORT_API Result get_current_motor_torque_independent_robot(SOCKETFD socketFd, int robotNum, std::vector<int>& motorTorqueIndependent);

/**
 * @brief 获取当前电机转速
 * @param motorSpeed 机器人电机转速 长度7 单位[RPM]
 * @param motorSpeedSync 外部轴电机转速 长度5 单位[RPM]
 */
EXPORT_API Result get_current_motor_speed(SOCKETFD socketFd, std::vector<int>& motorSpeed, std::vector<int>& motorSpeedSync);
EXPORT_API Result get_current_motor_speed_robot(SOCKETFD socketFd, int robotNum, std::vector<int>& motorSpeed, std::vector<int>& motorSpeedSync);

/**
 * @brief 获取机器人轴和外部轴的主、从动电机转速
 * @param motorSpeedSlave 机器人轴电机转速，7行4列，列0为主电机，列1-3为从动电机，单位[RPM]
 * @param motorSpeedSyncSlave 外部轴电机转速，5行4列，列0为主电机，列1-3为从动电机，单位[RPM]
 */
EXPORT_API Result get_current_motor_speed_slave(SOCKETFD socketFd, std::vector<std::vector<int>>& motorSpeedSlave, std::vector<std::vector<int>>& motorSpeedSyncSlave);
EXPORT_API Result get_current_motor_speed_slave_robot(SOCKETFD socketFd, int robotNum, std::vector<std::vector<int>>& motorSpeedSlave, std::vector<std::vector<int>>& motorSpeedSyncSlave);

/**
 * @brief 获取当前电机独立轴转速
 * @param motorSpeedIndependent 机器人独立轴电机转速 长度50 单位[RPM]
 */
EXPORT_API Result get_current_motor_speed_independent(SOCKETFD socketFd, std::vector<int>& motorSpeedIndependent);
EXPORT_API Result get_current_motor_speed_independent_robot(SOCKETFD socketFd, int robotNum, std::vector<int>& motorSpeedIndependent);

/**
 * @brief 获取当前电机负载
 * @param motorPayload 机器人电机转速 长度7 单位[%]
 * @param motorPayloadSync 外部轴电机转速 长度5 单位[%]
 */
EXPORT_API Result get_current_motor_payload(SOCKETFD socketFd, std::vector<double>& motorPayload, std::vector<double>& motorPayloadSync);
EXPORT_API Result get_current_motor_payload_robot(SOCKETFD socketFd, int robotNum, std::vector<double>& motorPayload, std::vector<double>& motorPayloadSync);

/**
 * @brief 获取机器人轴和外部轴的主、从动电机负载
 * @param motorPayloadSlave 机器人轴电机负载，7行4列，列0为主电机，列1-3为从动电机，单位[%]
 * @param motorPayloadSyncSlave 外部轴电机负载，5行4列，列0为主电机，列1-3为从动电机，单位[%]
 */
EXPORT_API Result get_current_motor_payload_slave(SOCKETFD socketFd, std::vector<std::vector<double>>& motorPayloadSlave, std::vector<std::vector<double>>& motorPayloadSyncSlave);
EXPORT_API Result get_current_motor_payload_slave_robot(SOCKETFD socketFd, int robotNum, std::vector<std::vector<double>>& motorPayloadSlave, std::vector<std::vector<double>>& motorPayloadSyncSlave);

/**
 * @brief 获取当前电机独立轴负载
 * @param motorPayloadIndependent 机器人电机独立轴转速 长度50 单位[%]
 */
EXPORT_API Result get_current_motor_payload_independent(SOCKETFD socketFd, std::vector<double>& motorPayloadIndependent);
EXPORT_API Result get_current_motor_payload_independent_robot(SOCKETFD socketFd, int robotNum, std::vector<double>& motorPayloadIndependent);

/**
 * @brief 获取当前编码位置
 * @param current_encoded 机器人当前编码位置 长度7
 * @param current_encoded_sync 外部轴当前编码位置 长度5
 */
EXPORT_API Result get_current_encoded_pos(SOCKETFD socketFd, std::vector<double>& current_encoded, std::vector<double>& current_encoded_sync);
EXPORT_API Result get_current_encoded_pos_robot(SOCKETFD socketFd, int robot_num, std::vector<double>& current_encoded, std::vector<double>& current_encoded_sync);

/**
 * @brief 获取机器人轴和外部轴的主、从动电机当前编码位置
 * @param current_encoded_slave 机器人轴编码位置，7行4列，列0为主电机，列1-3为从动电机
 * @param current_encoded_sync_slave 外部轴编码位置，5行4列，列0为主电机，列1-3为从动电机
 */
EXPORT_API Result get_current_encoded_pos_slave(SOCKETFD socketFd, std::vector<std::vector<double>>& current_encoded_slave, std::vector<std::vector<double>>& current_encoded_sync_slave);
EXPORT_API Result get_current_encoded_pos_slave_robot(SOCKETFD socketFd, int robotNum, std::vector<std::vector<double>>& current_encoded_slave, std::vector<std::vector<double>>& current_encoded_sync_slave);

/**
 * @brief 获取独立轴当前编码位置
 * @param current_encoded_independent 机器人独立轴当前编码位置 长度50
 */
EXPORT_API Result get_current_encoded_pos_independent(SOCKETFD socketFd, std::vector<double>& current_encoded_independent);
EXPORT_API Result get_current_encoded_pos_independent_robot(SOCKETFD socketFd, int robot_num, std::vector<double>& current_encoded_independent);

/**
 * @brief 获取当前末端线速度和轴速度
 * @param lineSpeed 末端线速度 单位[mm/s]
 * @param jointSpeed 关节速度 长度5 单位[度/s]
 * @param jointSpeedSync 外部轴关节速度 长度5 单位[度/s]
 */
EXPORT_API Result get_current_line_speed_and_joint_speed(SOCKETFD socketFd, double& lineSpeed, std::vector<double>& jointSpeed, std::vector<double>& jointSpeedSync);
EXPORT_API Result get_current_line_speed_and_joint_speed_robot(SOCKETFD socketFd, int robotNum, double& lineSpeed, std::vector<double>& jointSpeed, std::vector<double>& jointSpeedSync);

/**
 * @brief 获取指定坐标下的位置
 * @param name 点位名 P点，GP点，E点，GE点
 * @param targetCoord 目标坐标系  0 1 2 3 关节 直角 工具 用户
 * @param targetPos 转换后的位置 14位的点位（坐标系,角度/弧度,形态/左右手,工具号,用户坐标号,预留,预留,1轴,2轴,3轴,4轴,5轴,6轴,7轴）
 */
EXPORT_API Result get_target_coord_pos_value(SOCKETFD socketFd, std::string name, int targetCoord, std::vector<double>& targetPos);
EXPORT_API Result get_target_coord_pos_value_robot(SOCKETFD socketFd, int robotNum, std::string name, int targetCoord, std::vector<double>& targetPos);

/**
 * @brief 获取局部P点
 * @param name 点位名 P0001 - P9999
 * @param pos 转换后的位置 14位的点位（坐标系,角度/弧度,形态/左右手,工具号,用户坐标号,预留,预留,1轴,2轴,3轴,4轴,5轴,6轴,7轴）
 */
EXPORT_API Result get_local_pos_p_value(SOCKETFD socketFd, std::string name, std::vector<double>& pos);
EXPORT_API Result get_local_pos_p_value_robot(SOCKETFD socketFd, int robotNum, std::string name, std::vector<double>& pos);

/**
 * @brief 获取局部E点
 * @param name 点位名 E0001 - E9999
 * @param pos 转换后的位置 21位的点位  前七位：坐标系,角度/弧度,形态/左右手,工具号,用户坐标号,预留,预留
 * @param pos 7-13位：本体1-7轴位置    14-21位:外部轴
 */
EXPORT_API Result get_local_pos_e_value(SOCKETFD socketFd, std::string name, std::vector<double>& pos);
EXPORT_API Result get_local_pos_e_value_robot(SOCKETFD socketFd, int robotNum, std::string name, std::vector<double>& pos);

/**
 * @brief 获取当前电机电流（24.03接口）
 * @param motor_current 机器人电机电流 长度7 单位[‰]
 * @param motor_current_sync 外部轴电机电流 长度5 单位[‰]
 */
EXPORT_API Result get_current_motor_current(SOCKETFD socket_fd, std::vector<double>& motor_current, std::vector<double>& motor_current_sync);
EXPORT_API Result get_current_line_motor_current_robot(SOCKETFD socket_fd, int robotNum, std::vector<double>& motor_current, std::vector<double>& motor_current_sync);

/**
 * @brief 获取机器人轴和外部轴的主、从动电机电流（24.03接口）
 * @param motor_current_slave 机器人轴电机电流，7行4列，列0为主电机，列1-3为从动电机，单位[‰]
 * @param motor_current_sync_slave 外部轴电机电流，5行4列，列0为主电机，列1-3为从动电机，单位[‰]
 */
EXPORT_API Result get_current_motor_current_slave(SOCKETFD socketFd, std::vector<std::vector<double>>& motor_current_slave, std::vector<std::vector<double>>& motor_current_sync_slave);
EXPORT_API Result get_current_motor_current_slave_robot(SOCKETFD socketFd, int robotNum, std::vector<std::vector<double>>& motor_current_slave, std::vector<std::vector<double>>& motor_current_sync_slave);

/**
 * @brief 获取独立轴当前电机电流（24.03接口）
 * @param motor_current_independent 机器人独立轴电机电流 长度5 单位[‰]
 */
EXPORT_API Result get_current_motor_current_independent(SOCKETFD socket_fd, std::vector<double>& motor_current_independent);
EXPORT_API Result get_current_line_motor_current_independent_robot(SOCKETFD socket_fd, int robotNum, std::vector<double>& motor_current_independent);

/**
 * @brief 打开关节跟踪模式
 * @param vmax 速度约束 单位 度/秒
 * @param amax 加速度约束 单位 度/秒^2
 * @param jmax 加加速度约束 单位 度/秒^3
 */
EXPORT_API Result open_servoJ(SOCKETFD socketFd, std::vector<double> vmax, std::vector<double> amax, std::vector<double> jmax);

/**
 * @brief 关闭关节跟踪模式
 */
EXPORT_API Result close_servoJ(SOCKETFD socketFd);

/**
 * @brief 发送跟踪关节位置
 * @param q 目标位置 单位 度
 */
EXPORT_API Result set_servoJ_pos(SOCKETFD socketFd, std::vector<double> q);

/**
 * @brief 打开关节跟踪队列模式，需要先open_servoJ后才有效,打开后可以一次传一组点
 * @param cycle_time_ms 点位的周期,单位，ms
 */
EXPORT_API Result open_servoJ_queue_mode(SOCKETFD socketFd, int cycle_time_ms);

/**
 * @brief 关闭关节跟踪队列模式，需要先open_servoJ后才有效,打开后可以一次传一组点
 * @param cycle_time_ms 点位的周期,单位，ms
 */
EXPORT_API Result close_servoJ_queue_mode(SOCKETFD socketFd);

EXPORT_API Result append_servoJ_pos_to_queue(SOCKETFD socketFd, const std::vector<std::vector<double>>& q);

/**
 * @brief 预插补：根据起始位姿与运动指令列表计算插补点位序列
 * @param param 插补周期、起始位置、运动指令列表，见 PreInterpolationParam
 * @param out   out.exception 成功为 "successfully_calculated"，失败为错误描述；
 *              out.posList 为点位序列，逐点变长，含义由 param.outputCoord 决定：
 *                ACS      -> 关节角，单位 deg，长度 R
 *                MCS/UCS  -> 直角 [x,y,z,rx,ry,rz]，位置 mm、姿态 rad，长度 mcsDimension
 *                *EXT 点在末尾追加 P 个外部轴（直线轴 mm，旋转轴 deg）
 * @return SUCCESS / PARAM_ERR（入参错误）/ DISCONNECT / TIMEOUT / EXCEPTION（控制器计算失败）
 */
EXPORT_API Result pre_interpolation(SOCKETFD socketFd, const PreInterpolationParam& param, PreInterpolationResult& out);

#endif /* INCLUDE_API_NRC_INTERFACE_H_ */
