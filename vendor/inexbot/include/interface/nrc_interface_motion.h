/*
 * nrc_interface_motion.h
 */
#ifndef INCLUDE_CPP_INTERFACE_NRC_INTERFACE_MOTION_H_
#define INCLUDE_CPP_INTERFACE_NRC_INTERFACE_MOTION_H_
#include "cpp/parameter/nrc_define.h"
#include "cpp/parameter/nrc_interface_parameter.h"

//=============================示教模式下motion=========================
/**
 * @brief 开始点动
 * @param axis 轴号
 * @param dir 方向
 */
EXPORT_API Result robot_start_jogging(SOCKETFD socketFd, int axis, bool dir);
EXPORT_API Result robot_start_jogging_robot(SOCKETFD socketFd, int robotNum, int axis, bool dir);

/**
 * @brief 停止点动
 * @param axis 轴号
 */
EXPORT_API Result robot_stop_jogging(SOCKETFD socketFd, int axis);
EXPORT_API Result robot_stop_jogging_robot(SOCKETFD socketFd, int robotNum, int axis);

/**
 * @brief 回到设定的复位点
 */
EXPORT_API Result robot_go_to_reset_position(SOCKETFD socketFd);
EXPORT_API Result robot_go_to_reset_position_robot(SOCKETFD socketFd, int robotNum);

/**
 * @brief 回到设定的零点
 */
EXPORT_API Result robot_go_home(SOCKETFD socketFd);
EXPORT_API Result robot_go_home_robot(SOCKETFD socketFd, int robotNum);

/**
 * @brief 关节运动
 * @param moveCmd 运动指令结构体，详见 MoveCmd 定义
 * @note 25.01 控制器只读取 vel/coord/pos，忽略 acc、dec、configuration；
 *       其加速度与减速度固定取 vel 的值，构型由控制器自行推导。
 *       24.03 控制器会使用 configuration 选择逆解构型。
 */
EXPORT_API Result robot_movej(SOCKETFD socketFd, MoveCmd moveCmd);
EXPORT_API Result robot_movej_robot(SOCKETFD socketFd, int robotNum, MoveCmd moveCmd);

/**
 * @brief 直线运动
 * @param moveCmd 运动指令结构体，详见 MoveCmd 定义
 * @note 25.01 控制器只读取 vel/coord/pos，忽略 acc、dec、configuration；
 *       其加速度与减速度固定取 vel 的值，构型由控制器自行推导。
 *       24.03 控制器会使用 configuration 选择逆解构型。
 */
EXPORT_API Result robot_movel(SOCKETFD socketFd, MoveCmd moveCmd);
EXPORT_API Result robot_movel_robot(SOCKETFD socketFd, int robotNum, MoveCmd moveCmd);

/**
 * @brief 外部轴关节运动
 * @param moveCmd 运动指令结构体，详见 MoveCmd 定义
 */
EXPORT_API Result robot_extra_movej(SOCKETFD socketFd, MoveCmd moveCmd);
EXPORT_API Result robot_extra_movej_robot(SOCKETFD socketFd, int robotNum, MoveCmd moveCmd);

/**
 * @brief 外部轴直线运动
 * @param moveCmd 运动指令结构体，详见 MoveCmd 定义
 */
EXPORT_API Result robot_extra_movel(SOCKETFD socketFd, MoveCmd moveCmd);
EXPORT_API Result robot_extra_movel_robot(SOCKETFD socketFd, int robotNum, MoveCmd moveCmd);

#endif /* INCLUDE_CPP_INTERFACE_NRC_INTERFACE_MOTION_H_ */
