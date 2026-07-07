//
// Created by fanshuhua on 2026/6/12.
//

#ifndef CAPLUTILS_ERROR_CODE_H
#define CAPLUTILS_ERROR_CODE_H

enum ERROR_CODE_ENUM {
    CAPL_UTILS_SUCCESS = 1,
    // 参数错误
    CAPL_UTILS_INVALID_PARAMETER = -1,
    // 内部异常
    CAPL_UTILS_EXCEPTION = -2,
    // 缓冲区不足
    CAPL_UTILS_BUFFER_TOO_SMALL = -3,
    // 空指针
    CAPL_UTILS_NULL_POINTER = -4,

    // 定时器Timer创建失败
    CAPL_UTILS_TIMER_CREATE_FAILED = -10,
    // 定时器Timer设置失败
    CAPL_UTILS_TIMER_SET_FAILED = -11,
    // 定时器Timer取消失败
    CAPL_UTILS_TIMER_CANCEL_FAILED = -12,

    // SendCanMsg 相关错误码
    CAPL_UTILS_SEND_ERROR = -20,
    CAPL_UTILS_INVALID_CHANNEL = -21,
    CAPL_UTILS_MSG_ALREADY_EXISTS = -22,
    CAPL_UTILS_MSG_NOT_FOUND = -23,

    // 无法找到回调函数
    CAPL_UTILS_CALLBACK_NOT_FOUND = -30,

};

#endif //CAPLUTILS_ERROR_CODE_H
