#pragma once
#include "MessageBase.hpp"
#include <string>

namespace MvvmLight {

/**
 * @brief 通知消息
 * 
 * 传递字符串通知消息，类似于C#的NotificationMessage
 */
class NotificationMessage : public MessageBase {
public:
    /**
     * @brief 构造函数
     * @param notification 通知内容
     */
    explicit NotificationMessage(const std::string& notification)
        : MessageBase(""), notification_(notification) {}
    
    /**
     * @brief 构造函数
     * @param sender 发送者
     * @param notification 通知内容
     */
    NotificationMessage(const std::string& sender, const std::string& notification)
        : MessageBase(sender), notification_(notification) {}
    
    /**
     * @brief 构造函数
     * @param sender 发送者
     * @param target 目标接收者
     * @param notification 通知内容
     */
    NotificationMessage(const std::string& sender, const std::string& target, 
                       const std::string& notification)
        : MessageBase(sender, target), notification_(notification) {}
    
    /**
     * @brief 获取通知内容
     * @return 通知内容
     */
    const std::string& notification() const { 
        return notification_; 
    }

private:
    std::string notification_;
};

} // namespace MvvmLight
