/*
 * nrc_interface_collision.h
 */
#ifndef INCLUDE_CPP_INTERFACE_NRC_INTERFACE_COLLISION_H_
#define INCLUDE_CPP_INTERFACE_NRC_INTERFACE_COLLISION_H_
#include "cpp/parameter/nrc_define.h"
#include "cpp/parameter/nrc_interface_parameter.h"

/**
 * @brief 设置碰撞检测阈值
 * @param collisionpara 结构体，包含指令位置响应时间，误差允许时间，碰撞检测阈值（点动），碰撞检测阈值（指令），机器人轴数
 */
EXPORT_API Result set_collision_para(SOCKETFD socketFd, CollisionPara collisionpara);
EXPORT_API Result set_collision_para_robot(SOCKETFD socketFd, int robotNum, CollisionPara collisionpara);
#endif /* INCLUDE_CPP_INTERFACE_NRC_INTERFACE_COLLISION_H_ */
