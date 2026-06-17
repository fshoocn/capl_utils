//
// Created by fanshuhua on 2026/6/5.
//

#ifndef CAPLUTILS_CAPL_FUNCTION_CALLBACK_H
#define CAPLUTILS_CAPL_FUNCTION_CALLBACK_H

#include "CCL/VIA.h"

namespace CaplUtils {

    /**
     * @brief 检查 CAPL 函数参数类型是否匹配
     * @param capl_function CAPL 函数对象指针
     * @param return_type 期望的返回类型字符
     * @param params_type 期望的参数类型字符串
     * @return true 类型匹配，false 不匹配
     */
    bool checkCaplFuncParams(VIACaplFunction *capl_function, char return_type, const char *params_type);

    /**
     * @brief 获取 CAPL 函数对象并验证签名
     * @param function_name CAPL 函数名
     * @param return_type 期望的返回类型字符
     * @param params_type 期望的参数类型字符串
     * @return 成功返回 CAPL 函数指针（调用者负责 ReleaseCaplFunction），失败返回 nullptr
     */
    VIACaplFunction* getCaplFunc(const char* function_name, char return_type, const char* params_type);

} // namespace CaplUtils

#endif //CAPLUTILS_CAPL_FUNCTION_CALLBACK_H
