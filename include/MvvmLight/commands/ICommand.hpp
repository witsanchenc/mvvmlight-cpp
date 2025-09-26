#pragma once
#include "../events/EventArgs.hpp"
#include "../events/Event.hpp"
#include <functional>

namespace MvvmLight {

/**
 * @brief 命令接口
 * 
 * 类似于C#的ICommand接口，提供命令模式的基础功能
 */
class ICommand {
public:
    using CanExecuteChangedEventHandler = std::function<void(const EventArgs&)>;
    
    virtual ~ICommand() = default;
    
    /**
     * @brief 检查命令是否可以执行
     * @return 如果可以执行返回true，否则返回false
     */
    virtual bool canExecute() const = 0;
    
    /**
     * @brief 执行命令
     */
    virtual void execute() = 0;
    
    /**
     * @brief 获取可执行状态变更事件
     * @return 可执行状态变更事件的只读引用
     */
    virtual const Event<EventArgs>& canExecuteChanged() const = 0;
    
    /**
     * @brief 触发可执行状态变更事件
     */
    virtual void raiseCanExecuteChanged() = 0;
};

} // namespace MvvmLight
