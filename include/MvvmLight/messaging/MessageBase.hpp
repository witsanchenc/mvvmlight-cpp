#pragma once
#include <string>

namespace MvvmLight {

/**
 * @brief 消息基类
 * 
 * 所有消息都应该继承自此类
 */
class MessageBase {
public:
    /**
     * @brief 构造函数
     * @param sender 发送者
     * @param target 目标接收者，可选
     */
    MessageBase(const std::string& sender, const std::string& target = "")
        : sender_(sender), target_(target) {}
    
    virtual ~MessageBase() = default;
    
    /**
     * @brief 获取发送者
     * @return 发送者标识
     */
    const std::string& sender() const { return sender_; }
    
    /**
     * @brief 获取目标接收者
     * @return 目标接收者标识
     */
    const std::string& target() const { return target_; }

private:
    std::string sender_;
    std::string target_;
};

} // namespace MvvmLight
