/*
 * nrc_interface_independent_axis.h
 */
#ifndef INCLUDE_CPP_INTERFACE_NRC_INTERFACE_INDEPENDENT_AXIS_H_
#define INCLUDE_CPP_INTERFACE_NRC_INTERFACE_INDEPENDENT_AXIS_H_

#include "cpp/parameter/nrc_define.h"
#include "cpp/parameter/nrc_interface_parameter.h"

/**
 * @brief 新建独立轴参数(22.07版本没有该功能)
 * @param param 独立轴参数(详细参数在IndependentAxisParam结构体中说明)
 */
EXPORT_API Result new_independent_axis_param(SOCKETFD socketFd, int axis_num);
EXPORT_API Result new_independent_axis_param_robot(SOCKETFD socketFd, int robotNum, int axis_num);

/**
 * @brief 修改独立轴参数，先新建再修改(22.07版本没有该功能)
 * @param param 独立轴参数(详细参数在IndependentAxisParam结构体中说明)
 */
EXPORT_API Result modify_independent_axis_param(SOCKETFD socketFd, IndependentAxisParam& param);
EXPORT_API Result modify_independent_axis_param_robot(SOCKETFD socketFd, int robotNum, IndependentAxisParam& param);
/**
 * @brief 获取独立轴参数(22.07版本没有该功能)
 * @param num 独立轴编号
 * @param param 独立轴参数(详细参数在IndependentAxisParam结构体中说明)
 */
EXPORT_API Result get_independent_axis_param(SOCKETFD socketFd, int num, IndependentAxisParam& param);
EXPORT_API Result get_independent_axis_param_robot(SOCKETFD socketFd, int robotNum, int num, IndependentAxisParam& param);
/**
 * @brief 获取独立轴总数(22.07版本没有该功能)
 * @param sum 独立轴总数
 */
EXPORT_API Result get_axis_sum(SOCKETFD socketFd, int& sum);
EXPORT_API Result get_axis_sum_robot(SOCKETFD socketFd, int robotNum, int& sum);
/**
 * @brief 删除某个独立轴(22.07版本没有该功能)
 * @param num 将要删除的独立轴
 */
EXPORT_API Result delete_axis_sum(SOCKETFD socketFd, int& num);
EXPORT_API Result delete_axis_sum_robot(SOCKETFD socketFd, int robotNum, int& num);
/**
 * @brief 查询独立轴位置(22.07版本没有该功能)
 * @param num 要查询的独立轴
 * @param currentPos 独立轴位置
 */
EXPORT_API Result get_axis_position(SOCKETFD socketFd, int& num, double& currentPos);
EXPORT_API Result get_axis_position_robot(SOCKETFD socketFd, int robotNum, int& num, double& currentPos);
/**
 * @brief 独立轴零点标定(22.07版本没有该功能)
 * @param num 要标定的独立轴
 */
EXPORT_API Result independent_axis_zero_calibration(SOCKETFD socketFd, int num);
/**
 * @brief 设置独立轴PV和PP模式最大速度限制(22.07版本没有该功能)
 * @param maxVel 最大速度限制
 */
EXPORT_API Result set_independent_axis_pv_and_pp_mode_max_vel(SOCKETFD socketFd, unsigned int maxVel);
/**
 * @brief 获取独立轴PV和PP模式最大速度限制(22.07版本没有该功能)
 * @param maxVel 最大速度限制
 */
EXPORT_API Result get_independent_axis_pv_and_pp_mode_max_vel(SOCKETFD socketFd, unsigned int& maxVel);

/**
 * @brief 查询是否所有外部轴均处于从动轴绑定状态（24.03接口）
 * @param bound true：全部为从动轴控制；false：至少一个轴处于独立控制
 * @note 后端协议返回的是控制器全局状态，不区分机器人编号
 */
EXPORT_API Result get_axis_bind_state(SOCKETFD socketFd, bool& bound);
/**
 * @brief 独立控制轴PV运动 仅支持外部轴(22.07版本没有该功能)
 * @param param 运动参数(详细参数在IndependentAxisRun结构体中说明)
 */
EXPORT_API Result set_independent_axis_PV_run(SOCKETFD socketFd, IndependentAxisRun param);
/**
 * @brief 独立控制轴PV停止 仅支持外部轴(22.07版本没有该功能)
 * @param num 轴编号
 */
EXPORT_API Result set_independent_axis_PV_stop(SOCKETFD socketFd, int num);
/**
 * @brief 取消轴独立控制运动 仅支持外部轴(22.07版本没有该功能)
 * @param num 轴编号
 */
EXPORT_API Result cancel_independent_axis_move(SOCKETFD socketFd, int num);
EXPORT_API Result cancel_independent_axis_move_robot(SOCKETFD socketFd, int robotNum, int num);
/**
 * @brief 独立轴回零(22.07版本没有该功能)
 * @param num 轴编号
 */
EXPORT_API Result independent_axis_homing(SOCKETFD socketFd, int num);
/**
 * @brief 独立轴回零停止(22.07版本没有该功能)
 * @param num 轴编号
 */
EXPORT_API Result independent_axis_homing_stop(SOCKETFD socketFd, int num);
/**
 * @brief 独立轴点动(22.07版本没有该功能)
 * @param param 点动参数(详细参数在IndependentAxisRun结构体中说明)
 */
EXPORT_API Result independent_axis_jog(SOCKETFD socketFd, IndependentAxisRun param);

#endif /* INCLUDE_CPP_INTERFACE_NRC_INTERFACE_INDEPENDENT_AXIS_H_ */
