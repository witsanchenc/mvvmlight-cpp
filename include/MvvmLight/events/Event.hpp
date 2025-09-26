#pragma once
#include "Delegate.hpp"

namespace MvvmLight {

/**
 * @brief 事件类 - 只允许添加和移除处理器，不允许外部调用
 * 
 * 类似于C#的event关键字，提供类型安全的事件机制
 * 
 * @tparam Args 事件参数类型
 */
template<typename... Args>
class Event {
public:
    using DelegateType = Delegate<Args...>;
    using FunctionType = typename DelegateType::FunctionType;
    
    /**
     * @brief 添加事件处理器
     * @param handler 事件处理器函数
     */
    void operator+=(FunctionType handler) {
        delegate_ += handler;
    }
    
    /**
     * @brief 移除事件处理器
     * @param handler 要移除的事件处理器函数
     */
    void operator-=(FunctionType handler) {
        delegate_ -= handler;
    }
    
    /**
     * @brief 清空所有事件处理器
     */
    void clear() {
        delegate_.clear();
    }
    
    /**
     * @brief 获取事件处理器数量
     * @return 事件处理器数量
     */
    size_t size() const {
        return delegate_.size();
    }
    
    /**
     * @brief 检查是否为空
     * @return 如果没有事件处理器返回true
     */
    bool empty() const {
        return delegate_.empty();
    }

private:
    DelegateType delegate_;
    
    // 只有EventInvoker可以调用
    template<typename... T>
    friend class EventInvoker;
};

/**
 * @brief 事件调用器 - 只有拥有者可以调用事件
 * 
 * 用于在类内部触发事件，外部无法直接调用
 * 
 * @tparam Args 事件参数类型
 */
template<typename... Args>
class EventInvoker {
public:
    /**
     * @brief 构造函数
     * @param event 要控制的事件引用
     */
    explicit EventInvoker(Event<Args...>& event) : event_(event) {}
    
    /**
     * @brief 触发事件
     * @param args 事件参数
     */
    void operator()(Args... args) {
        event_.delegate_(args...);
    }

private:
    Event<Args...>& event_;
};

} // namespace MvvmLight
