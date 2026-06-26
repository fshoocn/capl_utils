//
// Created by fanshuhua on 2026/6/5.
//

#ifndef CAPLUTILS_SEND_CAN_MSG_H
#define CAPLUTILS_SEND_CAN_MSG_H
#include <cstdint>

#include "CCL/cdll.h"
#include "CCL/VIA.h"
#include <vector>

extern const std::vector<CAPL_DLL_INFO5> Send_Can_Msg_Export_List;

namespace SendCanMsg {

    enum class MsgState : uint8_t {
        Running,
        Paused,
    };

    struct CanMsg {
        uint8_t channel = 0;
        uint32_t identifier = 0;
        uint32_t flags = 0;

        uint8_t dataLength = 0;
        uint8_t data[64] = {0};

        int64_t period_ns = 0;
        int32_t timer_id = -1;

        MsgState state = MsgState::Running;

        // remaining_count < 0 表示无限发送 , = 0 代表暂停发送，> 0 代表剩余发送次数
        uint32_t remaining_count = -1;

        // 用 string 管理生命周期，避免裸指针
        VIACaplFunction * capl_callback = nullptr;
    };

    // 内部 API（供其他模块调用，非 CAPL 导出）
    // 给已注册的报文启动周期发送
    int32_t BindWithCycle(uint32_t identifier, double period_ms);

    // 添加一条周期报文发送任务，支持0.1ms
    int32_t CAPLPASCAL SendCanMsg_AddMsgWithCycle(uint8_t channel, uint32_t identifier, bool isRTR, bool isFDF, bool isBRS, const uint8_t* data, uint8_t dataLength, double period_ms);
    // 查询某个id的报文是否存在
    bool CAPLPASCAL SendCanMsg_HasMsg(uint32_t identifier);
    // 以指定周期发送某条报文指定次数
    int32_t CAPLPASCAL SendCanMsg_AddMsgWithCount(uint8_t channel, uint32_t identifier, bool isRTR, bool isFDF, bool isBRS, const uint8_t* data, uint8_t dataLength, double period_ms, uint32_t count);
    // 仅注册报文，不创建定时器，不启动发送。由调用方自行控制发送时机
    int32_t CAPLPASCAL SendCanMsg_RegisterMsg(uint8_t channel, uint32_t identifier, bool isRTR, bool isFDF, bool isBRS, const uint8_t* data, uint8_t dataLength);
    // 手动发送一次指定报文（需先通过 RegisterMsg 注册）
    int32_t CAPLPASCAL SendCanMsg_SendOnce(uint32_t identifier);

    // 修改一个已存在的周期性报文
    int32_t CAPLPASCAL SendCanMsg_UpdateMsg(uint32_t identifier, bool isRTR, bool isFDF, bool isBRS, const uint8_t* data, uint8_t dataLength);
    // 修改周期
    int32_t CAPLPASCAL SendCanMsg_UpdatePeriod(uint32_t identifier, double period_ms);
    // 修改数据
    int32_t CAPLPASCAL SendCanMsg_UpdateData(uint32_t identifier, const uint8_t* data, uint8_t dataLength);
    // 修改某个位置的数据字节
    int32_t CAPLPASCAL SendCanMsg_UpdateDataByte(uint32_t identifier, uint8_t index, uint8_t value);
    // 修改FDF标志
    int32_t CAPLPASCAL SendCanMsg_UpdateFDF(uint32_t identifier, bool isFDF);
    // 修改BRS标志
    int32_t CAPLPASCAL SendCanMsg_UpdateBRS(uint32_t identifier, bool isBRS);

    // 设定全局发送前回调函数
    int32_t CAPLPASCAL SendCanMsg_SetPreSendGlobalCallback(const char* callback_func_name);
    // 给指定id报文添加回调函数
    int32_t CAPLPASCAL SendCanMsg_SetMsgCallback(uint32_t identifier, const char* callback_func_name);
    // 取消id报文的回调函数
    int32_t CAPLPASCAL SendCanMsg_ClearMsgCallback(uint32_t identifier);

    // 删除一个周期性报文
    int32_t CAPLPASCAL SendCanMsg_RemoveMsg(uint32_t identifier);
    // 删除所有周期性报文
    int32_t CAPLPASCAL SendCanMsg_RemoveAll();
    // 停止所有报文的发送
    int32_t CAPLPASCAL SendCanMsg_PausedAll();
    // 恢复所有报文的发送
    int32_t CAPLPASCAL SendCanMsg_ResumeAll();
    // 暂停单条报文
    int32_t CAPLPASCAL SendCanMsg_PauseMsg(uint32_t identifier);
    // 恢复单条报文
    int32_t CAPLPASCAL SendCanMsg_ResumeMsg(uint32_t identifier);
}

#endif //CAPLUTILS_SEND_CAN_MSG_H
