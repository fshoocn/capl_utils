//
// Created by fanshuhua on 2026/6/30.
//

#ifndef CAPLUTILS_FILE_UTILS_H
#define CAPLUTILS_FILE_UTILS_H

#include <cstdint>
#include <vector>

#include "CCL/cdll.h"

extern const std::vector<CAPL_DLL_INFO5> File_Utils_Export_List;

namespace FileUtils {

    // ─── CAPL 导出函数 ────────────────────────────────────────────────────────

    /**
     * @brief 检测文件或文件夹是否存在
     *
     * @param path 文件或文件夹路径（UTF-8 字符串）
     * @return 1 存在，0 不存在，<0 错误码
     */
    int32_t CAPLPASCAL FileUtils_Exists(const char* path);

    /**
     * @brief 根据正则表达式检索是否存在匹配的文件或文件夹
     *
     * @param directory 搜索目录（UTF-8 字符串）
     * @param pattern   正则表达式模式
     * @param recursive 是否递归搜索子目录（0=否，非0=是）
     * @return 1 存在匹配项，0 无匹配，<0 错误码
     */
    int32_t CAPLPASCAL FileUtils_FindByRegex(const char* directory, const char* pattern, uint32_t recursive);

    /**
     * @brief 根据 glob 通配符检索是否存在匹配的文件或文件夹
     *
     * 支持通配符：* 匹配任意字符，? 匹配单个字符
     * 例如：ADD5*.mbf、log_????.txt、*.cpp
     *
     * @param directory 搜索目录（UTF-8 字符串）
     * @param pattern   glob 通配符模式
     * @param recursive 是否递归搜索子目录（0=否，非0=是）
     * @return 1 存在匹配项，0 无匹配，<0 错误码
     */
    int32_t CAPLPASCAL FileUtils_FindByGlob(const char* directory, const char* pattern, uint32_t recursive);

} // namespace FileUtils

#endif //CAPLUTILS_FILE_UTILS_H
