#pragma once
#include "MessageBase.hpp"
#include <string>

namespace MvvmLight {

/**
 * @brief 泛型消息
 * 
 * 可以携带任意类型数据的消息
 * 
 * @tparam T 消息内容类型
 */
template<typename T>
class GenericMessage : public MessageBase {
public:
    /**
     * @brief 构造函数
     * @param sender 发送者
     * @param content 消息内容
     */
    GenericMessage(const std::string& sender, const T& content)
        : MessageBase(sender), content_(content) {}
    
    /**
     * @brief 构造函数（无发送者）
     * @param content 消息内容
     */
    explicit GenericMessage(const T& content)
        : MessageBase("", ""), content_(content) {}
    
    /**
     * @brief 构造函数（带目标）
     * @param sender 发送者
     * @param target 目标接收者
     * @param content 消息内容
     */
    GenericMessage(const std::string& sender, const std::string& target, const T& content)
        : MessageBase(sender, target), content_(content) {}
    
    /**
     * @brief 获取消息内容
     * @return 消息内容
     */
    const T& content() const { 
        return content_; 
    }
    
    /**
     * @brief 设置消息内容
     * @param content 新的消息内容
     */
    void setContent(const T& content) {
        content_ = content;
    }

private:
    T content_;
};

} // namespace MvvmLight
