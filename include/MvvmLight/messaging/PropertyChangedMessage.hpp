#pragma once
#include "MessageBase.hpp"
#include <string>

namespace MvvmLight {

/**
 * @brief 属性变更消息
 * 
 * 用于广播属性变更消息，包含属性名称、旧值和新值
 * 
 * @tparam T 属性类型
 */
template<typename T>
class PropertyChangedMessage : public MessageBase {
public:
    /**
     * @brief 构造函数
     * @param sender 发送者
     * @param propertyName 属性名称
     * @param oldValue 旧值
     * @param newValue 新值
     */
    PropertyChangedMessage(const std::string& sender, 
                          const std::string& propertyName,
                          const T& oldValue, 
                          const T& newValue)
        : MessageBase(sender), 
          propertyName_(propertyName),
          oldValue_(oldValue),
          newValue_(newValue) {}
    
    /**
     * @brief 构造函数（无发送者）
     * @param propertyName 属性名称
     * @param oldValue 旧值
     * @param newValue 新值
     */
    PropertyChangedMessage(const std::string& propertyName,
                          const T& oldValue, 
                          const T& newValue)
        : MessageBase("", ""), 
          propertyName_(propertyName),
          oldValue_(oldValue),
          newValue_(newValue) {}
    
    /**
     * @brief 获取属性名称
     * @return 属性名称
     */
    const std::string& propertyName() const { 
        return propertyName_; 
    }
    
    /**
     * @brief 获取旧值
     * @return 旧值
     */
    const T& oldValue() const { 
        return oldValue_; 
    }
    
    /**
     * @brief 获取新值
     * @return 新值
     */
    const T& newValue() const { 
        return newValue_; 
    }

private:
    std::string propertyName_;
    T oldValue_;
    T newValue_;
};

} // namespace MvvmLight
