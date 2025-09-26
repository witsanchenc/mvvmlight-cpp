#pragma once

namespace MvvmLight {

/**
 * @brief 清理接口
 * 
 * 实现此接口的类需要提供资源清理功能
 */
class ICleanup {
public:
    virtual ~ICleanup() = default;
    
    /**
     * @brief 清理资源
     * 
     * 子类应该重写此方法来实现具体的清理逻辑
     */
    virtual void cleanup() = 0;
};

} // namespace MvvmLight
