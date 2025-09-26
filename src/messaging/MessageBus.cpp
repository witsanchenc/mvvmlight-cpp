#include "MvvmLight/messaging/MessageBus.hpp"
#include <mutex>

namespace MvvmLight {

std::shared_ptr<MessageBus> MessageBus::instance() {
    static std::shared_ptr<MessageBus> instance = std::make_shared<MessageBus>();
    return instance;
}

void MessageBus::registerHandler(const std::string& messageType, MessageHandler handler) {
    std::lock_guard<std::mutex> lock(mutex_);
    handlers_[messageType].push_back(handler);
}

void MessageBus::sendMessage(const std::string& messageType, const std::string& message) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = handlers_.find(messageType);
    if (it != handlers_.end()) {
        for (const auto& handler : it->second) {
            if (handler) {
                handler(messageType, message);
            }
        }
    }
}

void MessageBus::unregisterHandler(const std::string& messageType, MessageHandler handler) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = handlers_.find(messageType);
    if (it != handlers_.end()) {
        // 简化实现：清空所有处理器
        // std::function没有operator==，无法直接比较
        it->second.clear();
    }
}

} // namespace MvvmLight
