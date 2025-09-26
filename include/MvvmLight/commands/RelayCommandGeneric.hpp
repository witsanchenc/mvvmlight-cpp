#pragma once
#include "ICommand.hpp"
#include "../events/EventArgs.hpp"
#include "../events/Event.hpp"
#include <functional>

namespace MvvmLight {

/**
 * @brief 泛型中继命令实现
 * 
 * 支持参数的命令实现，类似于C#的RelayCommand<T>
 * 
 * @tparam T 命令参数类型
 */
template<typename T>
class RelayCommandGeneric : public ICommand {
public:
    using ExecuteFunction = std::function<void(T)>;
    using CanExecuteFunction = std::function<bool(T)>;
    
    /**
     * @brief 构造函数
     * @param execute 执行函数
     * @param canExecute 可执行检查函数，可选
     */
    RelayCommandGeneric(ExecuteFunction execute, 
                       CanExecuteFunction canExecute = nullptr)
        : executeFunc_(execute), canExecuteFunc_(canExecute) {}
    
    /**
     * @brief 检查命令是否可以执行
     * @param parameter 命令参数
     * @return 如果可以执行返回true，否则返回false
     */
    bool canExecute(T parameter) const {
        return canExecuteFunc_ ? canExecuteFunc_(parameter) : true;
    }
    
    /**
     * @brief 执行命令
     * @param parameter 命令参数
     */
    void execute(T parameter) {
        if (canExecute(parameter) && executeFunc_) {
            executeFunc_(parameter);
        }
    }
    
    /**
     * @brief 检查命令是否可以执行（无参数版本）
     * @return 如果可以执行返回true，否则返回false
     */
    bool canExecute() const override {
        return canExecuteFunc_ ? canExecuteFunc_(T{}) : true;
    }
    
    /**
     * @brief 执行命令（无参数版本）
     */
    void execute() override {
        if (canExecute() && executeFunc_) {
            executeFunc_(T{});
        }
    }
    
    /**
     * @brief 获取可执行状态变更事件
     * @return 可执行状态变更事件的只读引用
     */
    const Event<EventArgs>& canExecuteChanged() const override {
        return canExecuteChanged_;
    }
    
    /**
     * @brief 触发可执行状态变更事件
     */
    void raiseCanExecuteChanged() override {
        EventArgs args;
        canExecuteChangedInvoker_(args);
    }

private:
    ExecuteFunction executeFunc_;
    CanExecuteFunction canExecuteFunc_;
    
    // 可执行状态变更事件
    Event<EventArgs> canExecuteChanged_;
    EventInvoker<EventArgs> canExecuteChangedInvoker_{canExecuteChanged_};
};

} // namespace MvvmLight
