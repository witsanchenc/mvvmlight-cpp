#pragma once
#include <functional>
#include <vector>
#include <algorithm>

namespace MvvmLight {

/**
 * @brief 委托类 - 支持多播委托
 * 
 * 类似于C#的委托，支持添加、移除和调用多个函数
 * 
 * @tparam Args 函数参数类型
 */
template<typename... Args>
class Delegate {
public:
    using FunctionType = std::function<void(Args...)>;
    
    /**
     * @brief 添加处理器
     * @param handler 要添加的函数处理器
     */
    void operator+=(FunctionType handler) {
        handlers_.push_back(handler);
    }
    
    /**
     * @brief 移除处理器
     * @param handler 要移除的函数处理器
     */
    void operator-=(FunctionType handler) {
        handlers_.erase(
            std::remove(handlers_.begin(), handlers_.end(), handler),
            handlers_.end()
        );
    }
    
    /**
     * @brief 调用所有处理器
     * @param args 函数参数
     */
    void operator()(Args... args) {
        for (auto& handler : handlers_) {
            if (handler) {
                handler(args...);
            }
        }
    }
    
    /**
     * @brief 清空所有处理器
     */
    void clear() {
        handlers_.clear();
    }
    
    /**
     * @brief 获取处理器数量
     * @return 处理器数量
     */
    size_t size() const {
        return handlers_.size();
    }
    
    /**
     * @brief 检查是否为空
     * @return 如果没有处理器返回true
     */
    bool empty() const {
        return handlers_.empty();
    }

private:
    std::vector<FunctionType> handlers_;
};

} // namespace MvvmLight
