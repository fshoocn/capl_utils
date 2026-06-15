//
// Created by fanshuhua on 2026/6/5.
//

#ifndef CAPLUTILS_CAPL_FUNCTION_CALLBACK_H
#define CAPLUTILS_CAPL_FUNCTION_CALLBACK_H

#include "CCL/VIA.h"

bool checkCaplFuncParams(VIACaplFunction *capl_function, char return_type, const char *params_type);
VIACaplFunction* getCaplFunc(const char* function_name, char return_type, const char* params_type);

#endif //CAPLUTILS_CAPL_FUNCTION_CALLBACK_H
