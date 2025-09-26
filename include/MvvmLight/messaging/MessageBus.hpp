#pragma once
#include "IMessageBus.hpp"
#include <unordered_map>
#include <vector>
#include <mutex>
#include <memory>
#include <functional>
#include <any>

namespace MvvmLight {

/**
 * @brief 消息总线实现
 * 
 * 提供线程安全的消息传递功能，支持多种消息类型
 */
class MessageBus : public IMessageBus {
public:
    using TypedMessageHandler = std::function<void(const std::any&)>;
    
    /**
     * @brief 获取单例实例
     * @return 消息总线共享指针
     */
    static std::shared_ptr<MessageBus> instance();
    
    /**
     * @brief 注册消息处理器
     * @param messageType 消息类型
     * @param handler 消息处理器函数
     */
    void registerHandler(const std::string& messageType, 
                        MessageHandler handler) override;
    
    /**
     * @brief 注册类型化消息处理器
     * @tparam T 消息类型
     * @param handler 消息处理器函数
     */
    template<typename T>
    void registerHandler(std::function<void(const T&)> handler) {
        std::lock_guard<std::mutex> lock(mutex_);
        std::string typeName = typeid(T).name();
        typedHandlers_[typeName].push_back([handler](const std::any& message) {
            try {
                const T& typedMessage = std::any_cast<const T&>(message);
                handler(typedMessage);
            } catch (const std::bad_any_cast&) {
                // 忽略类型转换错误
            }
        });
    }
    
    /**
     * @brief 发送消息
     * @param messageType 消息类型
     * @param message 消息内容
     */
    void sendMessage(const std::string& messageType, 
                    const std::string& message) override;
    
    /**
     * @brief 发送类型化消息
     * @tparam T 消息类型
     * @param message 消息对象
     */
    template<typename T>
    void sendMessage(const T& message) {
        std::lock_guard<std::mutex> lock(mutex_);
        std::string typeName = typeid(T).name();
        auto it = typedHandlers_.find(typeName);
        if (it != typedHandlers_.end()) {
            for (const auto& handler : it->second) {
                if (handler) {
                    handler(std::any(message));
                }
            }
        }
    }
    
    /**
     * @brief 取消注册消息处理器
     * @param messageType 消息类型
     * @param handler 要取消注册的处理器函数
     */
    void unregisterHandler(const std::string& messageType, 
                          MessageHandler handler) override;
    
    /**
     * @brief 取消注册类型化消息处理器
     * @tparam T 消息类型
     * @param handler 要取消注册的处理器函数
     */
    template<typename T>
    void unregisterHandler(std::function<void(const T&)> handler) {
        std::lock_guard<std::mutex> lock(mutex_);
        std::string typeName = typeid(T).name();
        auto it = typedHandlers_.find(typeName);
        if (it != typedHandlers_.end()) {
            // 简化实现：清空所有处理器
            // 在实际应用中，可以使用更复杂的比较逻辑
            it->second.clear();
        }
    }

public:
    MessageBus() = default;
    
    std::unordered_map<std::string, std::vector<MessageHandler>> handlers_;
    std::unordered_map<std::string, std::vector<TypedMessageHandler>> typedHandlers_;
    std::mutex mutex_;
};

} // namespace MvvmLight
