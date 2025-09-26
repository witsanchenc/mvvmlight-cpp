#pragma once
#include <memory>

namespace MvvmLight {

/**
 * @brief 事件参数基类
 * 
 * 所有事件参数都应该继承自此类
 */
class EventArgs {
public:
    virtual ~EventArgs() = default;
    
    /**
     * @brief 获取空的事件参数实例
     * @return 空的事件参数共享指针
     */
    static std::shared_ptr<EventArgs> Empty() {
        static auto empty = std::make_shared<EventArgs>();
        return empty;
    }
};

} // namespace MvvmLight
