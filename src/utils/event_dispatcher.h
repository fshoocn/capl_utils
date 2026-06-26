//
// Created by fanshuhua on 2026/6/25.
//

#ifndef CAPLUTILS_EVENT_DISPATCHER_H
#define CAPLUTILS_EVENT_DISPATCHER_H

#include <cstring>
#include <string>

#include "eventpp/eventqueue.h"
#include "eventpp/utilities/anydata.h"
#include "eventpp/utilities/scopedremover.h"
#include "CCL/CCL.h"

// ============================================================================
// 事件类型定义
// ============================================================================

/**
 * @brief DLL 内部广播事件类型
 *
 * 由 CCL 生命周期钩子和 CAN 报文回调触发，DLL 内部各模块通过事件总线订阅。
 */
enum class AppEvent {
    DllLoaded,              // DLL 被加载
    MeasurementPreStart,    // 工程即将启动
    MeasurementStart,       // 工程启动
    MeasurementStop,        // 工程停止
    DllUnload,              // DLL 即将卸载
    CanMessageReceived,     // 收到 CAN 报文
    SendTaskRemoving,       // 发送任务即将被删除（同步广播，此时任务仍存在）
};

// ============================================================================
// 事件数据定义
// ============================================================================

/**
 * @brief CAN 报文事件数据
 *
 * 复制自 cclCanMessage 的关键字段，生命周期独立于 CCL 内部缓冲区。
 */
struct CanMsgEvent {
    int32_t  channel;
    uint32_t id;
    uint32_t flags;
    uint8_t  dir;
    uint8_t  dataLength;
    uint8_t  data[64];
};

/**
 * @brief 发送任务删除事件数据
 *
 * 由 SendCanMsg::RemoveMsg / RemoveAll 在删除前同步广播，
 * 绑定模块监听此事件可清理自身关联数据。
 */
struct SendTaskRemovingEvent {
    uint32_t identifier;
};

// ============================================================================
// AnyData 容量计算
// ============================================================================

/**
 * @brief 计算所有事件数据类型的最大尺寸
 *
 * 用于实例化 AnyData<N>，确保所有事件数据都能在栈上存储，无需堆分配。
 * 当新增事件数据类型时，在此处添加即可。
 */
constexpr std::size_t AppEventMaxSize = eventpp::maxSizeOf<
    CanMsgEvent,
    SendTaskRemovingEvent,
    std::string
>();

// ============================================================================
// 事件总线定义
// ============================================================================

/**
 * @brief Policies：单线程 + 自定义事件提取
 *
 * DLL 运行在 CANoe 单线程环境中，无需加锁。
 */
struct AppEventPolicies {
    using Threading = eventpp::SingleThreading;

    static AppEvent getEvent(const AppEvent event, const eventpp::AnyData<AppEventMaxSize>&) {
        return event;
    }
};

/**
 * @brief 事件总线类型
 *
 * 使用 EventQueue 实现异步事件队列：
 *   - enqueue() 入队（不立即触发）
 *   - process() 批量派发
 *   - dispatch() 同步立即派发
 *
 * 回调原型：void(AppEvent, const AnyData&)
 * 监听者通过 AnyData 的隐式转换或 get<T>() 获取具体数据。
 */
using AppEventBus = eventpp::EventQueue<
    AppEvent,
    void(const AppEvent, const eventpp::AnyData<AppEventMaxSize>&),
    AppEventPolicies
>;

/**
 * @brief RAII 监听者管理器
 *
 * 在对象/模块生命周期内注册监听者，销毁时自动移除。
 * 典型用法：在 MeasurementPreStart 时注册，MeasurementStop 时自动清理。
 */
using AppEventListener = eventpp::ScopedRemover<AppEventBus>;

// ============================================================================
// 全局事件总线访问
// ============================================================================

/**
 * @brief 获取全局事件总线单例
 *
 * 使用 Meyers' Singleton，线程安全（C++11 保证）。
 * DLL 加载时构造，DLL 卸载时析构。
 */
inline AppEventBus& getAppEventBus() {
    static AppEventBus instance;
    return instance;
}

// ============================================================================
// 便捷派发函数
// ============================================================================

/**
 * @brief 同步派发事件（立即触发所有监听者）
 * @param event  事件类型
 * @param data   事件数据（可选，通过 AnyData 隐式转换）
 */
inline void dispatchEvent(AppEvent event) {
    getAppEventBus().dispatch(event, eventpp::AnyData<AppEventMaxSize>(std::string("")));
}

template <typename T>
inline void dispatchEvent(AppEvent event, const T& data) {
    getAppEventBus().dispatch(event, eventpp::AnyData<AppEventMaxSize>(data));
}

/**
 * @brief 异步派发事件（入队，等待 process() 时触发）
 * @param event  事件类型
 * @param data   事件数据（可选）
 */
inline void enqueueEvent(AppEvent event) {
    getAppEventBus().enqueue(event, eventpp::AnyData<AppEventMaxSize>{std::string("")});
}

template <typename T>
inline void enqueueEvent(AppEvent event, const T& data) {
    getAppEventBus().enqueue(event, eventpp::AnyData<AppEventMaxSize>(data));
}

/**
 * @brief 处理事件队列中所有待派发事件
 *
 * 在主循环或合适时机调用，批量触发所有入队事件。
 */
inline bool processEvents() {
    return getAppEventBus().process();
}

#endif //CAPLUTILS_EVENT_DISPATCHER_H
