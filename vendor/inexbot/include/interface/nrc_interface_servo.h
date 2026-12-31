/*
 * nrc_interface_servo.h
 */
#ifndef INCLUDE_CPP_INTERFACE_NRC_INTERFACE_SERVO_H_
#define INCLUDE_CPP_INTERFACE_NRC_INTERFACE_SERVO_H_
#include "cpp/parameter/nrc_define.h"
#include "cpp/parameter/nrc_interface_parameter.h"

/*--------------------------------------------7000端口功能--------------------------------------------*/

/**
 * @brief 7000端口查询状态
 * 需要连接7000端口
        SOCKETFD fd7000 = connect_robot("192.168.1.13","7000");
 *
 */
EXPORT_API Result get_robot_state(SOCKETFD socketFd, RobotState& param);
EXPORT_API Result get_robot_state_robot(SOCKETFD socketFd, int robotNum, RobotState& param);

/**
 * @brief 7000端口状态返回的回调函数
 * 需要连接7000端口
        SOCKETFD fd7000 = connect_robot("192.168.1.13","7000");
 *
 */
EXPORT_API Result robot_state_callback(SOCKETFD socketFd, void (*function)(const char* message));

/**
 * @brief 外部点移动
 * 需要连接7000端口
        SOCKETFD fd7000 = connect_robot("192.168.1.13","7000");
        servo_move(fd7000, servoMove);
 *
 */
EXPORT_API Result servo_move(SOCKETFD socketFd, ServoMovePara servoMove);
EXPORT_API Result servo_move_robot(SOCKETFD socketFd, int robotNum, ServoMovePara servoMove);

/**
 * @brief 开启伺服点位运动控制
 * @param statue  1-开启  0-关闭
 * 需要连接7000端口
        SOCKETFD fd7000 = connect_robot("192.168.1.13","7000");
        star_servo_point_position_motion_control(fd7000, statue);
 *
 */
EXPORT_API Result enable_servo_position_motion_control(SOCKETFD socketFd, bool statue);
EXPORT_API Result enable_servo_position_motion_control_robot(SOCKETFD socketFd, int robotNum, bool statue);

/**
 * @brief 伺服点位运动控制
 * 需要连接7000端口
        SOCKETFD fd7000 = connect_robot("192.168.1.13","7000");
        servo_point_position_motion_control(fd7000, servoMove);
 *
 */
EXPORT_API Result servo_point_position_motion_control(SOCKETFD socketFd, ServoPointMovePara servoMove);
EXPORT_API Result servo_point_position_motion_control_robot(SOCKETFD socketFd, int robotNum, ServoPointMovePara servoMove);
#endif /* INCLUDE_CPP_INTERFACE_NRC_INTERFACE_SERVO_H_ */
