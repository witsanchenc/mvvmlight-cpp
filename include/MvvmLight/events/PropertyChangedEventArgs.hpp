#pragma once
#include "EventArgs.hpp"
#include <string>

namespace MvvmLight {

/**
 * @brief 属性变更事件参数
 * 
 * 当属性值发生变更时使用此事件参数
 */
class PropertyChangedEventArgs : public EventArgs {
public:
    /**
     * @brief 构造函数
     * @param propertyName 发生变更的属性名称
     */
    explicit PropertyChangedEventArgs(const std::string& propertyName)
        : propertyName_(propertyName) {}
    
    /**
     * @brief 获取属性名称
     * @return 属性名称
     */
    const std::string& propertyName() const { 
        return propertyName_; 
    }

private:
    std::string propertyName_;
};

} // namespace MvvmLight
