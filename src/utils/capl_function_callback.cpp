//
// Created by fanshuhua on 2026/6/5.
//

#include "capl_function_callback.h"
#include "CCL/CCL_Internal.h"

#include <cstring>

namespace CaplUtils {

    bool checkCaplFuncParams(VIACaplFunction *capl_function, char return_type, const char *params_type) {

        char      type;
        int32     pcount;

        // 获取函数返回数据类型
        VIAResult rc = capl_function->ResultType(&type);
        if (rc!=kVIA_OK || type!=return_type)
        {
            return false;
        }

        // check number of parameters
        rc = capl_function->ParamCount(&pcount);
        if (rc!=kVIA_OK || strlen(params_type)!=pcount )
        {
            return false;
        }

        // check type of parameters
        for (int i=0; i<pcount; ++i)
        {
            rc = capl_function->ParamType(&type, i);
            if (rc!=kVIA_OK || type!=params_type[i])
            {
                // cclPrintf("sCheckParams: Parameter %d type mismatch: expected %c, got %c", i, params_type[i], type);
                return false;
            }
        }
        return true;
    }

    VIACaplFunction * getCaplFunc(const char* function_name, char return_type, const char* params_type) {

        VIAService* via_service = CANalyzerCANoeCLibrary::cclGetVIAService();
        if (via_service == nullptr) {
            return nullptr;
        }

        VIACaplFunction* function;
        VIANode* capl_node = nullptr;
        // get capl_node function object
        via_service->GetCurrentNode(&capl_node);
        if (capl_node == nullptr) {
            return nullptr;
        }

        VIAResult rc =  capl_node->GetCaplFunction(&function, function_name);
        if (rc!=kVIA_OK || function==nullptr)
        {
            // cclPrintf("sGetCaplFunc: GetCaplFunction failed for %s with VIAResult=%d", fname, rc);
            return nullptr;
        }

        // check signature of function
        if ( checkCaplFuncParams(function, return_type, params_type) )
        {
            return function;
        }
        capl_node->ReleaseCaplFunction(function);
        return nullptr;
    }

} // namespace CaplUtils
