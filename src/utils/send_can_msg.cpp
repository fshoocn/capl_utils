//
// Created by fanshuhua on 2026/6/5.
//

#include "send_can_msg.h"

#include <cmath>
#include <map>
#include <ranges>
#include <utility>

#include "capl_function_callback.h"
#include "error_code.h"
#include "event_dispatcher.h"
#include "CCL/CCL.h"
#include "CCL/CCL_Internal.h"
#include "CCL/VIA_CAN.h"

using CaplUtils::checkCaplFuncParams;
using CaplUtils::getCaplFunc;

const std::vector<CAPL_DLL_INFO5> Send_Can_Msg_Export_List = {
    {"SendCanMsg_AddMsgWithCycle", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_AddMsgWithCycle), CAPL_CONTEXT_ALL,
     "SendCanMsg", "添加一个周期报文，周期最小支持0.1ms，大于0表示添加成功", 'L', 8, "bdbbbBbF", "\000\000\000\000\000\001\000\000",
{"channel", "identifier", "isRTR", "isFDF", "isBRS", "data", "dataLength", "period_ms"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_RegisterMsg", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_RegisterMsg), CAPL_CONTEXT_ALL,
"SendCanMsg", "仅注册报文，不创建定时器，由调用方自行控制发送时机，返回任务句柄（>0表示成功）", 'L', 7, "bdbbbBb", "\000\000\000\000\000\001\000",
{"channel", "identifier", "isRTR", "isFDF", "isBRS", "data", "dataLength"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_SendOnce", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_SendOnce), CAPL_CONTEXT_ALL,
"SendCanMsg", "手动发送一次指定报文，会触发全局和单条报文的前置回调", 'L', 1, "D", "\000",
{"handle"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_AddMsgWithCount", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_AddMsgWithCount), CAPL_CONTEXT_ALL,
 "SendCanMsg", "添加一个报文，并发送指定次数，发送完成后会进入暂停(Paused)状态", 'L', 9, "bdbbbBbFd", "\000\000\000\000\000\001\000\000\000",
 {"channel", "identifier", "isRTR", "isFDF", "isBRS", "data", "dataLength", "period_ms", "count"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_HasMsg", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_HasMsg), CAPL_CONTEXT_ALL,
     "SendCanMsg", "查询某个任务是否存在，大于0表示存在", 'L', 1, "D", "\000",
     {"handle"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_UpdateMsg", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_UpdateMsg), CAPL_CONTEXT_ALL,
     "SendCanMsg", "更新报文信息", 'L', 6, "ddddBb", "\000\000\000\000\001\000",
     {"handle", "isRTR", "isFDF", "isBRS", "data", "dataLength"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_UpdatePeriod", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_UpdatePeriod), CAPL_CONTEXT_ALL,
     "SendCanMsg", "更新报文周期,并将报文状态改为running", 'L', 2, "dF", "\000\000",
     {"handle", "period_ms"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_UpdateData", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_UpdateData), CAPL_CONTEXT_ALL,
     "SendCanMsg", "更新报文数据信息", 'L', 3, "DBb", "\000\001\000",
     {"handle", "data", "dataLength"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_UpdateDataByte", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_UpdateDataByte), CAPL_CONTEXT_ALL,
     "SendCanMsg", "更新报文中指定的某个字节", 'L', 3, "DDD", "\000\000\000",
     {"handle", "index", "value"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_UpdateFDF", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_UpdateFDF), CAPL_CONTEXT_ALL,
     "SendCanMsg", "更新FDF标志位", 'L', 2, "DD", "\000\000",
     {"handle", "isFDF"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_UpdateBRS", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_UpdateBRS), CAPL_CONTEXT_ALL,
     "SendCanMsg", "更新BRS标志位", 'L', 2, "DD", "\000\000",
     {"handle", "isBRS"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_SetPreSendGlobalCallback", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_SetPreSendGlobalCallback), CAPL_CONTEXT_ALL,
     "SendCanMsg", "设置全局发送前置回调，DLL会在CAPL中找到对应函数，然后传入报文id和data，参数类型为dword和byte[]", 'L', 1, "C", "\001",
     {"callback_func_name"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_SetMsgCallback", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_SetMsgCallback), CAPL_CONTEXT_ALL,
     "SendCanMsg", "设置单条报文的前置回调，传入报文id和data，参数类型为dword和byte[]，与通用回调的执行顺序是先执行通用再执行单条报文回调", 'L', 2, "DC", "\000\001",
     {"handle", "callback_func_name"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_ClearMsgCallback", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_ClearMsgCallback), CAPL_CONTEXT_ALL,
     "SendCanMsg", "删除某个报文的前置回调", 'L', 1, "D", "\000",
     {"handle"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_RemoveMsg", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_RemoveMsg), CAPL_CONTEXT_ALL,
     "SendCanMsg", "删除某个报文", 'L', 1, "D", "\000",
     {"handle"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_RemoveAll", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_RemoveAll), CAPL_CONTEXT_ALL,
     "SendCanMsg", "删除所有报文", 'L', 0, "", "",
     {}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_PausedAll", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_PausedAll), CAPL_CONTEXT_ALL,
     "SendCanMsg", "暂停所有报文", 'L', 0, "", "",
     {}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_ResumeAll", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_ResumeAll), CAPL_CONTEXT_ALL,
     "SendCanMsg", "恢复所有报文", 'L', 0, "", "",
     {}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_PauseMsg", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_PauseMsg), CAPL_CONTEXT_ALL,
     "SendCanMsg", "暂停单条报文", 'L', 1, "D", "\000",
     {"handle"}, CAPL_FUNCTION_FLAG_DEFAULT},

    {"SendCanMsg_ResumeMsg", reinterpret_cast<CAPL_FARCALL>(SendCanMsg::SendCanMsg_ResumeMsg), CAPL_CONTEXT_ALL,
     "SendCanMsg", "恢复单条报文", 'L', 1, "D", "\000",
     {"handle"}, CAPL_FUNCTION_FLAG_DEFAULT},
};

namespace SendCanMsg {

    static int64_t PeriodMsToNs(double period_ms) {
        const double normalized_period_ms = (period_ms < 0.1) ? 0.1 : period_ms;
        return static_cast<int64_t>(std::llround(normalized_period_ms * 1000000.0));
    }

    uint32_t gNextHandle = 1;  // 自增句柄，从1开始，0表示无效
    std::map<uint32_t, CanMsg> gMsgMap;              // key: handle
    std::map<int32_t, uint32_t> gTimerToHandleMap;   // key: timerID, value: handle
    std::map<std::pair<uint8_t, uint32_t>, uint32_t> gChannelIdToHandleMap;  // key: (channel, identifier), value: handle

    VIACaplFunction* gPreSendCallback = nullptr;  // 全局发送前回调

    void send_msg_callback(VIACaplFunction* capl_callback,uint32 id,uint8_t data[]) {
        if (capl_callback == nullptr) {return;}
        // Prepare the parameters for the call stack of CAPL. The stack grows
        // from top to down, so the first parameter in the parameter list is the last
        // one in memory. CAPL uses also a 32 bit alignment for the parameters.
        // Arrays uses an 8 byte (64 bit DLL: 12 byte) on the stack, 4 Bytes for the number of element,
        // and 4 bytes (64 bit DLL: 8 byte) for the pointer to the array
        uint32 numberOfDatabytes = 64;
        #ifdef _WIN64
                uint8 params[32];                           // parameters for call stack, 32 Bytes total (8 bytes per parameter, reverse order of parameters)
                memcpy(params+24, &controlcode,       1);   // third parameter,                  offset 24, 1 Bytes
                memcpy(params+16, &numberOfDatabytes, 4);   // second parameter (array size),    offset 16, 4 Bytes
                memcpy(params+ 8, &databytes,         8);   // second parameter (array pointer), offset  8, 8 Bytes
                memcpy(params+ 0, &flags,             4);   // first  parameter,                 offset  0, 4 Bytes
        #else
                uint8 params[12];                           // parameters for call stack, 16 Bytes total
                memcpy(params+ 0, &numberOfDatabytes, 4);   // second parameter (array size),    offset  4, 4 Bytes
                memcpy(params+ 4, &data,         4);   // second parameter (array pointer), offset  8, 4 Bytes
                memcpy(params+ 8, &id,             4);   // first  parameter,                 offset 12, 4 Bytes
        #endif
        unsigned int result;
        // cclPrintf("Calling CaplUtils_SendMsgCallback");
        capl_callback->Call( &result, params);
    }

    static int32_t send(CanMsg& can_msg) {
        VIACan *canBus = CANalyzerCANoeCLibrary::cclGetCanBus(can_msg.channel);
        if (!canBus) {
            return CAPL_UTILS_INVALID_CHANNEL;
        }

        if (gPreSendCallback != nullptr) {
            send_msg_callback(gPreSendCallback, can_msg.identifier, can_msg.data);
        }

        if (can_msg.capl_callback != nullptr) {
            send_msg_callback(can_msg.capl_callback, can_msg.identifier, can_msg.data);
        }

        uint8 txReqCount = 0;  // 0 代表无限尝试
        VIAResult rc = canBus->OutputMessage3(can_msg.channel, can_msg.identifier, can_msg.flags, txReqCount, can_msg.dataLength, can_msg.data);
        if (rc != kVIA_OK) {
            return CAPL_UTILS_SEND_ERROR;
        }
        return CAPL_UTILS_SUCCESS;
    }
    // 周期发送定时回调函数
    static void timer_callback(int64_t time, int32_t timerID) {
        const auto timer_it = gTimerToHandleMap.find(timerID);
        if (timer_it == gTimerToHandleMap.end()) {
            return;
        }
        const auto can_msg_it = gMsgMap.find(timer_it->second);
        if (can_msg_it == gMsgMap.end()) {
            return;
        }
        CanMsg& can_msg = can_msg_it->second;
        if (can_msg.state != MsgState::Running) {
            return;
        }
        send(can_msg);
        // 指定发送次数时，减少1次
        if (can_msg.remaining_count > 0) {
            can_msg.remaining_count -= 1;
        }
        // 若发送次数为0，则结束发送，否则继续设定定时器
        if (can_msg.remaining_count == 0) {
            cclTimerCancel(timerID);
            can_msg.state = MsgState::Paused;
        } else {
            // 重新设定定时器，继续下一次发送
            cclTimerSet(timerID, can_msg.period_ns);
        }
    }

    // ─── 内部公共逻辑 ─────────────────────────────────────────────────────────

    static int32_t registerMsg(uint8_t channel, uint32_t identifier, bool isRTR, bool isFDF,
        bool isBRS, const uint8_t* data, uint8_t dataLength) {
        if (channel > 32 || dataLength > 64) {
            return CAPL_UTILS_INVALID_PARAMETER;
        }
        // 检查同一通道内是否存在相同ID的报文
        auto key = std::make_pair(channel, identifier);
        if (gChannelIdToHandleMap.contains(key)) {
            return CAPL_UTILS_MSG_ALREADY_EXISTS;
        }

        CanMsg can_msg;
        can_msg.handle = gNextHandle++;
        can_msg.channel = channel;
        can_msg.identifier = identifier;
        can_msg.dataLength = dataLength;
        can_msg.period_ns = 0;
        can_msg.timer_id = -1;
        can_msg.state = MsgState::Paused;
        can_msg.remaining_count = 0;

        can_msg.flags = (
            isRTR ? kVIA_CAN_RemoteFrame : 0) |
            (isFDF ? kVIA_CAN_EDL : 0) |
            (isBRS ? kVIA_CAN_BRS : 0);

        if (data && dataLength > 0) {
            memcpy(can_msg.data, data, dataLength);
        }

        gMsgMap[can_msg.handle] = can_msg;
        gChannelIdToHandleMap[key] = can_msg.handle;
        return can_msg.handle;
    }

    // ─── 仅注册（不创建定时器）─────────────────────────────────────────────────

    int32_t CAPLPASCAL SendCanMsg_RegisterMsg(uint8_t channel, uint32_t identifier, bool isRTR, bool isFDF,
        bool isBRS, const uint8_t* data, uint8_t dataLength) {
        return registerMsg(channel, identifier, isRTR, isFDF, isBRS, data, dataLength);
    }

    int32_t CAPLPASCAL SendCanMsg_SendOnce(uint32_t handle) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        return send(it->second);
    }

    // ─── 内部 API ─────────────────────────────────────────────────────────────

    uint32_t LookupHandle(uint8_t channel, uint32_t identifier) {
        auto it = gChannelIdToHandleMap.find(std::make_pair(channel, identifier));
        return (it != gChannelIdToHandleMap.end()) ? it->second : 0;
    }

    uint32_t LookupHandleByIdentifier(uint32_t identifier) {
        for (const auto& [key, handle] : gChannelIdToHandleMap) {
            if (key.second == identifier) return handle;
        }
        return 0;
    }

    int32_t BindWithCycle(uint32_t handle, double period_ms) {
        if (!std::isfinite(period_ms) || period_ms <= 0)
            return CAPL_UTILS_INVALID_PARAMETER;
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        CanMsg& msg = it->second;
        // 如果已有定时器，先取消
        if (msg.timer_id >= 0) {
            cclTimerCancel(msg.timer_id);
            gTimerToHandleMap.erase(msg.timer_id);
        }
        int32_t timerID = cclTimerCreate(timer_callback);
        if (timerID < 0) return CAPL_UTILS_TIMER_CREATE_FAILED;
        msg.timer_id = timerID;
        msg.period_ns = PeriodMsToNs(period_ms);
        msg.state = MsgState::Running;
        msg.remaining_count = -1; // 无限发送
        gTimerToHandleMap[timerID] = handle;
        cclTimerSet(timerID, msg.period_ns);
        return CAPL_UTILS_SUCCESS;
    }

    // ─── 添加（周期） ─────────────────────────────────────────────────────────

    int32_t CAPLPASCAL SendCanMsg_AddMsgWithCycle(uint8_t channel, uint32_t identifier, bool isRTR, bool isFDF, bool isBRS,
        const uint8_t *data, uint8_t dataLength, double period_ms) {
        cclPrintf("SendCanMsg_AddMsgWithCycle called with channel=%d, identifier=0x%X, isRTR=%d, isFDF=%d, isBRS=%d, dataLength=%d, period_ms=%.2f",
            channel, identifier, isRTR, isFDF, isBRS, dataLength, period_ms);
        if (!std::isfinite(period_ms)) return CAPL_UTILS_INVALID_PARAMETER;

        int32_t handle = registerMsg(channel, identifier, isRTR, isFDF, isBRS, data, dataLength);
        if (handle < 0) return handle;  // 错误码为负数

        int32_t result = BindWithCycle(handle, period_ms);
        if (result != CAPL_UTILS_SUCCESS) {
            gChannelIdToHandleMap.erase(std::make_pair(channel, identifier));
            gMsgMap.erase(handle);
            return result;
        }
        return handle;
    }


    int32_t CAPLPASCAL SendCanMsg_SetPreSendGlobalCallback(const char* callback_func_name) {
        if (callback_func_name == nullptr) {
            return CAPL_UTILS_INVALID_PARAMETER;
        }
        VIANode* node = nullptr;
        CANalyzerCANoeCLibrary::cclGetVIAService()->GetCurrentNode(&node);
        if (node == nullptr) {
            return CAPL_UTILS_EXCEPTION;
        }
        if (gPreSendCallback != nullptr) {
            node->ReleaseCaplFunction(gPreSendCallback);
            gPreSendCallback = nullptr;
        }
        node->GetCaplFunction(&gPreSendCallback, callback_func_name);
        if (gPreSendCallback == nullptr) {
            return CAPL_UTILS_CALLBACK_NOT_FOUND;
        }
        if (checkCaplFuncParams(gPreSendCallback, 'V', "DB")) {
            return CAPL_UTILS_SUCCESS;
        }
        node->ReleaseCaplFunction(gPreSendCallback);
        gPreSendCallback = nullptr;
        return CAPL_UTILS_INVALID_PARAMETER;
    }

    // ─── 查询 ───────────────────────────────────────────────────────────────

    bool CAPLPASCAL SendCanMsg_HasMsg(uint32_t handle) {
        return gMsgMap.contains(handle);
    }

    // ─── 添加（指定次数） ────────────────────────────────────────────────────

    int32_t CAPLPASCAL SendCanMsg_AddMsgWithCount(uint8_t channel, uint32_t identifier, bool isRTR, bool isFDF,
        bool isBRS, const uint8_t* data, uint8_t dataLength, double period_ms, uint32_t count) {
        if (count == 0) return CAPL_UTILS_INVALID_PARAMETER;
        int32_t handle = SendCanMsg_AddMsgWithCycle(channel, identifier, isRTR, isFDF, isBRS, data, dataLength, period_ms);
        if (handle < 0) return handle;
        gMsgMap[handle].remaining_count = count;
        return handle;
    }

    // ─── 修改 ────────────────────────────────────────────────────────────────

    int32_t CAPLPASCAL SendCanMsg_UpdateMsg(uint32_t handle, bool isRTR, bool isFDF, bool isBRS,
        const uint8_t* data, uint8_t dataLength) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (dataLength > 64) return CAPL_UTILS_INVALID_PARAMETER;
        CanMsg& msg = it->second;
        msg.flags = (isRTR ? kVIA_CAN_RemoteFrame : 0u) |
                    (isFDF ? kVIA_CAN_EDL        : 0u) |
                    (isBRS ? kVIA_CAN_BRS         : 0u);
        msg.dataLength = dataLength;
        if (data && dataLength > 0) memcpy(msg.data, data, dataLength);
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_UpdatePeriod(uint32_t handle, double period_ms) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (!std::isfinite(period_ms)) return CAPL_UTILS_INVALID_PARAMETER;
        it->second.period_ns = PeriodMsToNs(period_ms);
        it->second.state = MsgState::Running;
        // 立即以新周期重新触发定时器
        if (it->second.timer_id < 0) {
            it->second.timer_id = cclTimerCreate(timer_callback);
            if (it->second.timer_id < 0) {
                return CAPL_UTILS_TIMER_CREATE_FAILED;
            }
            gTimerToHandleMap[it->second.timer_id] = handle;
        }else {
            cclTimerCancel(it->second.timer_id);
        }
        cclTimerSet(it->second.timer_id, it->second.period_ns);
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_UpdateData(uint32_t handle, const uint8_t* data, uint8_t dataLength) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (!data || dataLength == 0 || dataLength > 64) return CAPL_UTILS_INVALID_PARAMETER;
        it->second.dataLength = dataLength;
        memcpy(it->second.data, data, dataLength);
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_UpdateDataByte(uint32_t handle, uint8_t index, uint8_t value) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (index >= it->second.dataLength) return CAPL_UTILS_INVALID_PARAMETER;
        it->second.data[index] = value;
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_UpdateFDF(uint32_t handle, bool isFDF) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (isFDF) it->second.flags |=  kVIA_CAN_EDL;
        else       it->second.flags &= ~static_cast<uint32_t>(kVIA_CAN_EDL);
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_UpdateBRS(uint32_t handle, bool isBRS) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (isBRS) it->second.flags |=  kVIA_CAN_BRS;
        else       it->second.flags &= ~static_cast<uint32_t>(kVIA_CAN_BRS);
        return CAPL_UTILS_SUCCESS;
    }

    // ─── 回调 ────────────────────────────────────────────────────────────────

    int32_t CAPLPASCAL SendCanMsg_SetMsgCallback(uint32_t handle, const char* callback_func_name) {
        if (callback_func_name == nullptr) return CAPL_UTILS_INVALID_PARAMETER;
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        VIANode* node = nullptr;
        CANalyzerCANoeCLibrary::cclGetVIAService()->GetCurrentNode(&node);
        if (node == nullptr) return CAPL_UTILS_EXCEPTION;
        if (it->second.capl_callback != nullptr) {
            node->ReleaseCaplFunction(it->second.capl_callback);
            it->second.capl_callback = nullptr;
        }
        node->GetCaplFunction(&it->second.capl_callback, callback_func_name);
        if (it->second.capl_callback == nullptr) return CAPL_UTILS_CALLBACK_NOT_FOUND;
        if (checkCaplFuncParams(it->second.capl_callback, 'V', "DB")) return CAPL_UTILS_SUCCESS;
        node->ReleaseCaplFunction(it->second.capl_callback);
        it->second.capl_callback = nullptr;
        return CAPL_UTILS_INVALID_PARAMETER;
    }

    int32_t CAPLPASCAL SendCanMsg_ClearMsgCallback(uint32_t handle) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (it->second.capl_callback != nullptr) {
            VIANode* node = nullptr;
            CANalyzerCANoeCLibrary::cclGetVIAService()->GetCurrentNode(&node);
            if (node != nullptr) node->ReleaseCaplFunction(it->second.capl_callback);
            it->second.capl_callback = nullptr;
        }
        return CAPL_UTILS_SUCCESS;
    }

    // ─── 删除 / 停止 / 暂停 ──────────────────────────────────────────────────

    int32_t CAPLPASCAL SendCanMsg_RemoveMsg(uint32_t handle) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        // 广播删除前事件（此时任务仍存在，监听者可访问数据）
        dispatchEvent(AppEvent::SendTaskRemoving, SendTaskRemovingEvent{handle});
        CanMsg& msg = it->second;
        if (msg.timer_id >= 0) {
            cclTimerCancel(msg.timer_id);
            gTimerToHandleMap.erase(msg.timer_id);
        }
        if (msg.capl_callback != nullptr) {
            VIANode* node = nullptr;
            CANalyzerCANoeCLibrary::cclGetVIAService()->GetCurrentNode(&node);
            if (node != nullptr) node->ReleaseCaplFunction(msg.capl_callback);
        }
        gChannelIdToHandleMap.erase(std::make_pair(msg.channel, msg.identifier));
        gMsgMap.erase(it);
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_RemoveAll() {
        // 广播删除前事件（此时所有任务仍存在）
        for (const auto& [handle, msg] : gMsgMap) {
            dispatchEvent(AppEvent::SendTaskRemoving, SendTaskRemovingEvent{handle});
        }
        VIANode* node = nullptr;
        CANalyzerCANoeCLibrary::cclGetVIAService()->GetCurrentNode(&node);
        for (const auto &msg: gMsgMap | std::views::values) {
            if (msg.timer_id >= 0) cclTimerCancel(msg.timer_id);
            if (msg.capl_callback != nullptr && node != nullptr) {
                node->ReleaseCaplFunction(msg.capl_callback);
            }
        }
        gMsgMap.clear();
        gTimerToHandleMap.clear();
        gChannelIdToHandleMap.clear();
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_PausedAll() {
        for (auto &msg: gMsgMap | std::views::values) {
            msg.state = MsgState::Paused;
        }
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_ResumeAll() {
        for (auto &msg: gMsgMap | std::views::values) {
            if (msg.state == MsgState::Paused && msg.remaining_count != 0) {
                msg.state = MsgState::Running;
                // 定时器已停止（state非Running时未续定），需要重新触发
                if (msg.period_ns > 0 ) {cclTimerSet(msg.timer_id, msg.period_ns);}
            }
        }
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_PauseMsg(uint32_t handle) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (it->second.state == MsgState::Running) {
            it->second.state = MsgState::Paused;
        }
        return CAPL_UTILS_SUCCESS;
    }

    int32_t CAPLPASCAL SendCanMsg_ResumeMsg(uint32_t handle) {
        auto it = gMsgMap.find(handle);
        if (it == gMsgMap.end()) return CAPL_UTILS_MSG_NOT_FOUND;
        if (it->second.state == MsgState::Paused && it->second.remaining_count != 0) {
            it->second.state = MsgState::Running;
            // 定时器因 Paused 时 early-return 而已停止，需重新触发
            if (it->second.period_ns > 0 ) {cclTimerSet(it->second.timer_id, it->second.period_ns);}
        }
        return CAPL_UTILS_SUCCESS;
    }

} // namespace SendCanMsg

