/*
 * nrc_interface_drag.h
 */
#ifndef INCLUDE_CPP_INTERFACE_NRC_INTERFACE_DRAG_H_
#define INCLUDE_CPP_INTERFACE_NRC_INTERFACE_DRAG_H_
#include "cpp/parameter/nrc_define.h"
#include "cpp/parameter/nrc_interface_parameter.h"

/**
 * @brief 设置拖拽示教的拖拽方式
 * @param mode 拖拽模式  0-无  1-3D鼠标  2-力矩模式 3-位置 (22.07版本没有位置模式)
 */
EXPORT_API Result set_drag_mode(SOCKETFD socketFd, int mode);
EXPORT_API Result set_drag_mode_robot(SOCKETFD socketFd, int robotNum, int mode);

/**
 * @brief 设置位置拖动参数的笛卡尔空间线速度限制和关节空间速度限制(22.07版本没有该功能)
 * @param DragParam 位置拖动参数(详细参数在DragParam结构体中说明)
 */
EXPORT_API Result set_position_drag_params(SOCKETFD socketFd, DragParam& param);
EXPORT_API Result set_position_drag_params_robot(SOCKETFD socketFd, int robotNum, DragParam& param);

#endif /* INCLUDE_CPP_INTERFACE_NRC_INTERFACE_DRAG_H_ */
