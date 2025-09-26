#pragma once
#include <functional>
#include <string>

namespace MvvmLight {

/**
 * @brief 消息总线接口
 * 
 * 提供消息传递功能，类似于C#的Messenger类
 */
class IMessageBus {
public:
    using MessageHandler = std::function<void(const std::string&, const std::string&)>;
    
    virtual ~IMessageBus() = default;
    
    /**
     * @brief 注册消息处理器
     * @param messageType 消息类型
     * @param handler 消息处理器函数
     */
    virtual void registerHandler(const std::string& messageType, 
                                MessageHandler handler) = 0;
    
    /**
     * @brief 发送消息
     * @param messageType 消息类型
     * @param message 消息内容
     */
    virtual void sendMessage(const std::string& messageType, 
                           const std::string& message) = 0;
    
    /**
     * @brief 发送类型化消息
     * @tparam T 消息类型
     * @param message 消息对象
     */
    template<typename T>
    void sendMessage(const T& message) {
        // 默认实现：子类应该重写此方法
        // 这里只是占位符，实际应该由MessageBus实现
        sendMessage(typeid(T).name(), "TypeMessage");
    }
    
    /**
     * @brief 取消注册消息处理器
     * @param messageType 消息类型
     * @param handler 要取消注册的处理器函数
     */
    virtual void unregisterHandler(const std::string& messageType, 
                                  MessageHandler handler) = 0;
};

} // namespace MvvmLight
