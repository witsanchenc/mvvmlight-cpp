#pragma once
#include "MvvmLight/core/ViewModelBase.hpp"
#include "MvvmLight/commands/RelayCommand.hpp"
#include "MvvmLight/messaging/MessageBus.hpp"
#include "MvvmLight/messaging/NotificationMessage.hpp"
#include <string>
#include <memory>
#include <vector>

/**
 * @brief 消息传递示例ViewModel
 * 
 * 演示消息传递系统的使用
 */
class MessagingViewModel : public MvvmLight::ViewModelBase {
public:
    MessagingViewModel();
    ~MessagingViewModel();
    
    /**
     * @brief 获取消息列表
     * @return 消息列表
     */
    const std::vector<std::string>& messages() const { return messages_; }
    
    /**
     * @brief 获取当前消息
     * @return 当前消息
     */
    const std::string& currentMessage() const { return currentMessage_; }
    
    /**
     * @brief 设置当前消息
     * @param message 新消息
     */
    void setCurrentMessage(const std::string& message);
    
    /**
     * @brief 获取发送命令
     * @return 发送命令
     */
    std::shared_ptr<MvvmLight::ICommand> sendCommand() const { 
        return sendCommand_; 
    }
    
    /**
     * @brief 获取清除命令
     * @return 清除命令
     */
    std::shared_ptr<MvvmLight::ICommand> clearCommand() const { 
        return clearCommand_; 
    }

private:
    void onSendMessage();
    void onClearMessages();
    void onMessageReceived(const MvvmLight::NotificationMessage& message);
    
    std::string currentMessage_ = "";
    std::vector<std::string> messages_;
    std::shared_ptr<MvvmLight::ICommand> sendCommand_;
    std::shared_ptr<MvvmLight::ICommand> clearCommand_;
};
