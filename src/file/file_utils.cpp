//
// Created by fanshuhua on 2026/6/30.
//

#include "file_utils.h"

#include <cstring>
#include <filesystem>
#include <regex>
#include <string>

#include "../utils/error_code.h"

const std::vector<CAPL_DLL_INFO5> File_Utils_Export_List = {
    {"FileUtils_Exists", reinterpret_cast<CAPL_FARCALL>(FileUtils::FileUtils_Exists), CAPL_CONTEXT_ALL,
     "FileUtils", "Check if file or directory exists, 1=found, 0=not found", 'L', 1, "C", "\001",
     {"path"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"FileUtils_FindByRegex", reinterpret_cast<CAPL_FARCALL>(FileUtils::FileUtils_FindByRegex), CAPL_CONTEXT_ALL,
     "FileUtils", "Search by regex pattern, 1=found, 0=not found", 'L', 3, "CCD", "\001\001\000",
     {"directory", "pattern", "recursive"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"FileUtils_FindByGlob", reinterpret_cast<CAPL_FARCALL>(FileUtils::FileUtils_FindByGlob), CAPL_CONTEXT_ALL,
     "FileUtils", "Search by glob wildcard (* ?), 1=found, 0=not found", 'L', 3, "CCD", "\001\001\000",
     {"directory", "pattern", "recursive"}, CAPL_FUNCTION_FLAG_DEFAULT},
};

namespace FileUtils {

    // glob 通配符转正则表达式
    static std::string globToRegex(const char* glob) {
        std::string regex;
        regex.reserve(std::strlen(glob) * 2);
        regex += '^';  // 匹配开头
        for (const char* p = glob; *p; ++p) {
            switch (*p) {
                case '*': regex += ".*"; break;      // * → 匹配任意字符
                case '?': regex += '.'; break;       // ? → 匹配单个字符
                case '.': regex += "\\."; break;     // . → 转义
                case '\\': regex += "\\\\"; break;   // \ → 转义
                case '+': regex += "\\+"; break;
                case '^': regex += "\\^"; break;
                case '$': regex += "\\$"; break;
                case '(': regex += "\\("; break;
                case ')': regex += "\\)"; break;
                case '[': regex += "\\["; break;
                case ']': regex += "\\]"; break;
                case '{': regex += "\\{"; break;
                case '}': regex += "\\}"; break;
                case '|': regex += "\\|"; break;
                default:  regex += *p; break;
            }
        }
        regex += '$';  // 匹配结尾
        return regex;
    }

    int32_t CAPLPASCAL FileUtils_Exists(const char* path) {
        if (path == nullptr) return CAPL_UTILS_INVALID_PARAMETER;
        std::error_code ec;
        return std::filesystem::exists(path, ec) ? 1 : 0;
    }

    int32_t CAPLPASCAL FileUtils_FindByRegex(const char* directory, const char* pattern, uint32_t recursive) {
        if (directory == nullptr || pattern == nullptr) return CAPL_UTILS_INVALID_PARAMETER;

        std::error_code ec;
        if (!std::filesystem::exists(directory, ec)) return 0;

        try {
            const std::regex re(pattern);

            if (recursive != 0) {
                for (const auto& entry : std::filesystem::recursive_directory_iterator(directory, ec)) {
                    if (std::regex_match(entry.path().filename().string(), re)) {
                        return 1;
                    }
                }
            } else {
                for (const auto& entry : std::filesystem::directory_iterator(directory, ec)) {
                    if (std::regex_match(entry.path().filename().string(), re)) {
                        return 1;
                    }
                }
            }
        } catch (const std::regex_error&) {
            return CAPL_UTILS_INVALID_PARAMETER;
        }

        return 0;
    }

    int32_t CAPLPASCAL FileUtils_FindByGlob(const char* directory, const char* pattern, uint32_t recursive) {
        if (directory == nullptr || pattern == nullptr) return CAPL_UTILS_INVALID_PARAMETER;

        // 将 glob 转换为正则表达式
        const std::string regexPattern = globToRegex(pattern);

        // 复用 FindByRegex 的逻辑
        return FileUtils_FindByRegex(directory, regexPattern.c_str(), recursive);
    }

} // namespace FileUtils
