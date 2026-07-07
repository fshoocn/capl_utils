#include "capl_function_handle.h"

#include <cstring>
#include <utility>

#include "error_code.h"
#include "CCL/CCL_Internal.h"

bool CaplFunctionHandle::validate(char return_type, const char* params_type) const {
    if (!function_) return false;

    // 验证返回类型
    char actual_type;
    if (function_->ResultType(&actual_type) != kVIA_OK || actual_type != return_type) {
        return false;
    }

    // 验证参数数量
    int32_t params_count = 0;
    if (function_->ParamCount(&params_count) != kVIA_OK) {
        return false;
    }

    if (!params_type) {
        return params_count == 0;  // nullptr 表示无参数
    }

    size_t expected_len = strlen(params_type);
    if (static_cast<size_t>(params_count) != expected_len) {
        return false;
    }

    // 验证每个参数类型
    for (int i = 0; i < params_count; ++i) {
        char actual_param_type;
        if (function_->ParamType(&actual_param_type, i) != kVIA_OK ||
            actual_param_type != params_type[i]) {
            return false;
            }
    }

    return true;
}

CaplFunctionHandle::CaplFunctionHandle(const char* function_name, char return_type, const char* params_type)
{
    VIAService* via_service = CANalyzerCANoeCLibrary::cclGetVIAService();
    if (!via_service) return;

    if (via_service->GetCurrentNode(&node_) != kVIA_OK || !node_) {
        node_ = nullptr;
        return;
    }

    if (node_->GetCaplFunction(&function_, function_name) != kVIA_OK || !function_) {
        function_ = nullptr;
        node_ = nullptr;
        return;
    }

    // 验证逻辑：失败时统一清理
    if (!validate(return_type, params_type)) {
        release();
    }
}
CaplFunctionHandle::~CaplFunctionHandle() {
    release();
}

// 移动语义
CaplFunctionHandle::CaplFunctionHandle(CaplFunctionHandle&& other) noexcept
    : function_(std::exchange(other.function_, nullptr)),
      node_(std::exchange(other.node_, nullptr)) {}

CaplFunctionHandle& CaplFunctionHandle::operator=(CaplFunctionHandle&& other) noexcept {
    if (this != &other) {
        release();
        function_ = std::exchange(other.function_, nullptr);
        node_ = std::exchange(other.node_, nullptr);
    }
    return *this;
}

int32 CaplFunctionHandle::Call(uint32_t *result, void *params) const {
    if (!function_) return CAPL_UTILS_NULL_POINTER;
    return function_->Call(result, params);
}

int32 CaplFunctionHandle::CallReturnsDouble(double *result, void *params) const {
    if (!function_) return CAPL_UTILS_NULL_POINTER;
    return function_->CallReturnsDouble(result, params);
}

bool CaplFunctionHandle::valid() const {
    return function_ != nullptr;
}
void CaplFunctionHandle::release(){
    if (function_ && node_) {
        node_->ReleaseCaplFunction(function_);
    }
    function_ = nullptr;
    node_ = nullptr;
}
