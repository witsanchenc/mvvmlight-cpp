#pragma once
#include "ICommand.hpp"
#include "../events/EventArgs.hpp"
#include "../events/Event.hpp"
#include <functional>

namespace MvvmLight {

/**
 * @brief 中继命令实现
 * 
 * 将命令的执行逻辑委托给函数对象，类似于C#的RelayCommand
 */
class RelayCommand : public ICommand {
public:
    using ExecuteFunction = std::function<void()>;
    using CanExecuteFunction = std::function<bool()>;
    
    /**
     * @brief 构造函数
     * @param execute 执行函数
     * @param canExecute 可执行检查函数，可选
     */
    RelayCommand(ExecuteFunction execute, 
                 CanExecuteFunction canExecute = nullptr);
    
    /**
     * @brief 检查命令是否可以执行
     * @return 如果可以执行返回true，否则返回false
     */
    bool canExecute() const override;
    
    /**
     * @brief 执行命令
     */
    void execute() override;
    
    /**
     * @brief 获取可执行状态变更事件
     * @return 可执行状态变更事件的只读引用
     */
    const Event<EventArgs>& canExecuteChanged() const override;
    
    /**
     * @brief 触发可执行状态变更事件
     */
    void raiseCanExecuteChanged() override;

private:
    ExecuteFunction executeFunc_;
    CanExecuteFunction canExecuteFunc_;
    
    // 可执行状态变更事件
    Event<EventArgs> canExecuteChanged_;
    EventInvoker<EventArgs> canExecuteChangedInvoker_{canExecuteChanged_};
};

} // namespace MvvmLight
