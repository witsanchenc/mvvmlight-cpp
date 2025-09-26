#pragma once
#include <functional>
#include <memory>
#include <type_traits>

namespace MvvmLight {

/**
 * @brief 弱引用函数包装器
 * 
 * 提供弱引用功能，防止循环引用导致的内存泄漏
 * 
 * @tparam Signature 函数签名
 */
template<typename Signature>
class WeakFunction;

template<typename R, typename... Args>
class WeakFunction<R(Args...)> {
public:
    using FunctionType = std::function<R(Args...)>;
    
    /**
     * @brief 构造函数
     * @param func 要包装的函数
     * @param keepTargetAlive 是否保持目标对象存活，默认false
     */
    WeakFunction(FunctionType func, bool keepTargetAlive = false)
        : keepTargetAlive_(keepTargetAlive) {
        if (keepTargetAlive) {
            strongFunc_ = func;
        } else {
            // 创建弱引用包装
            weakFunc_ = std::make_shared<FunctionType>(func);
        }
    }
    
    /**
     * @brief 检查函数是否仍然有效
     * @return 如果函数仍然有效返回true
     */
    bool isAlive() const {
        return keepTargetAlive_ || !weakFunc_.expired();
    }
    
    /**
     * @brief 调用函数
     * @param args 函数参数
     * @return 函数返回值
     */
    R operator()(Args... args) {
        if (keepTargetAlive_) {
            if (strongFunc_) {
                return strongFunc_(args...);
            }
        } else {
            auto func = weakFunc_.lock();
            if (func) {
                return (*func)(args...);
            }
        }
        
        // 如果函数无效，返回默认值
        if constexpr (std::is_void_v<R>) {
            return;
        } else {
            return R{};
        }
    }
    
    /**
     * @brief 检查是否为空
     * @return 如果为空返回true
     */
    bool empty() const {
        if (keepTargetAlive_) {
            return !strongFunc_;
        } else {
            return weakFunc_.expired();
        }
    }

private:
    bool keepTargetAlive_;
    FunctionType strongFunc_;
    std::weak_ptr<FunctionType> weakFunc_;
};

} // namespace MvvmLight
