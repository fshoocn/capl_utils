#pragma once
#include <cstdint>

#include "CCL/VIA.h"

class CaplFunctionHandle {
public:
    CaplFunctionHandle() = default;

    explicit CaplFunctionHandle(const char* function_name, char return_type, const char* params_type);

    ~CaplFunctionHandle();

    // 禁止拷贝
    CaplFunctionHandle(const CaplFunctionHandle&) = delete;
    CaplFunctionHandle& operator=(const CaplFunctionHandle&) = delete;

    CaplFunctionHandle(CaplFunctionHandle&& other) noexcept;
    CaplFunctionHandle& operator=(CaplFunctionHandle&& other) noexcept;

    /*
     * 为 CAPL 的调用栈准备参数。
     * 栈从栈顶向下增长，因此参数列表中的第一个参数是内存中的最后一个。
     * CAPL 的参数采用 32 位对齐。数组在栈上占用 8 字节（64 位 DLL：12 字节），元素个数占用 4 字节，
     * 指向数组的指针占用 4 字节（64 位 DLL：8 字节）
     */
    int32 Call (uint32_t* result, void* params) const;
    int32 CallReturnsDouble (double* result, void* params) const;
    bool valid() const;
    void release();

private:
    VIACaplFunction* function_ = nullptr;
    VIANode* node_ = nullptr;  // 缓存 node，避免每次 release 时重新获取

    bool validate(char return_type, const char* params_type) const;
};
