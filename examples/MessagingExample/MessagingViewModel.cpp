#include "MessagingViewModel.hpp"
#include <iostream>
#include <sstream>

MessagingViewModel::MessagingViewModel() 
    : MvvmLight::ViewModelBase() {
    
    // 初始化命令
    sendCommand_ = std::make_shared<MvvmLight::RelayCommand>(
        [this]() { onSendMessage(); },
        [this]() { return !currentMessage_.empty(); }
    );
    
    clearCommand_ = std::make_shared<MvvmLight::RelayCommand>(
        [this]() { onClearMessages(); },
        [this]() { return !messages_.empty(); }
    );
    
    // 注册消息处理器
    auto messageBus = std::dynamic_pointer_cast<MvvmLight::MessageBus>(messageBus_);
    if (messageBus) {
        messageBus->registerHandler<MvvmLight::NotificationMessage>(
            [this](const MvvmLight::NotificationMessage& message) {
                onMessageReceived(message);
            }
        );
    }
}

MessagingViewModel::~MessagingViewModel() {
    // 取消注册消息处理器
    auto messageBus = std::dynamic_pointer_cast<MvvmLight::MessageBus>(messageBus_);
    if (messageBus) {
        // 这里应该取消注册，但简化处理
    }
}

void MessagingViewModel::setCurrentMessage(const std::string& message) {
    setProperty(currentMessage_, message, "CurrentMessage");
    sendCommand_->raiseCanExecuteChanged();
}

void MessagingViewModel::onSendMessage() {
    if (!currentMessage_.empty()) {
        // 发送通知消息
        MvvmLight::NotificationMessage message("MessagingViewModel", currentMessage_);
        messageBus_->sendMessage(message);
        
        // 清空当前消息
        setCurrentMessage("");
    }
}

void MessagingViewModel::onClearMessages() {
    messages_.clear();
    raisePropertyChanged("Messages");
    clearCommand_->raiseCanExecuteChanged();
}

void MessagingViewModel::onMessageReceived(const MvvmLight::NotificationMessage& message) {
    std::stringstream ss;
    ss << "[" << time(nullptr) << "] " << message.notification();
    messages_.push_back(ss.str());
    
    raisePropertyChanged("Messages");
    clearCommand_->raiseCanExecuteChanged();
    
    std::cout << "Received message: " << message.notification() << std::endl;
}
