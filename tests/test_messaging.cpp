#include <gtest/gtest.h>
#include "MvvmLight/messaging/IMessageBus.hpp"
#include "MvvmLight/messaging/MessageBus.hpp"
#include "MvvmLight/messaging/MessageBase.hpp"
#include "MvvmLight/messaging/NotificationMessage.hpp"
#include <memory>
#include <string>

TEST(MessageBusTest, SingletonInstance) {
    auto bus1 = MvvmLight::MessageBus::instance();
    auto bus2 = MvvmLight::MessageBus::instance();
    
    EXPECT_EQ(bus1, bus2);
}

TEST(MessageBusTest, RegisterAndSendMessage) {
    auto bus = MvvmLight::MessageBus::instance();
    
    std::string receivedMessage;
    std::string receivedType;
    
    auto handler = [&receivedType, &receivedMessage](const std::string& type, const std::string& message) {
        receivedType = type;
        receivedMessage = message;
    };
    
    // 注册处理器
    bus->registerHandler("TEST_MESSAGE", handler);
    
    // 发送消息
    bus->sendMessage("TEST_MESSAGE", "Hello World");
    
    EXPECT_EQ(receivedType, "TEST_MESSAGE");
    EXPECT_EQ(receivedMessage, "Hello World");
}

TEST(MessageBusTest, MultipleHandlers) {
    auto bus = MvvmLight::MessageBus::instance();
    
    int handler1Count = 0;
    int handler2Count = 0;
    
    auto handler1 = [&handler1Count](const std::string&, const std::string&) {
        handler1Count++;
    };
    
    auto handler2 = [&handler2Count](const std::string&, const std::string&) {
        handler2Count++;
    };
    
    // 注册多个处理器
    bus->registerHandler("MULTI_MESSAGE", handler1);
    bus->registerHandler("MULTI_MESSAGE", handler2);
    
    // 发送消息
    bus->sendMessage("MULTI_MESSAGE", "test");
    
    EXPECT_EQ(handler1Count, 1);
    EXPECT_EQ(handler2Count, 1);
}

TEST(NotificationMessageTest, Constructor) {
    MvvmLight::NotificationMessage msg("sender", "target", "notification");
    
    EXPECT_EQ(msg.sender(), "sender");
    EXPECT_EQ(msg.target(), "target");
    EXPECT_EQ(msg.notification(), "notification");
}

TEST(NotificationMessageTest, SimpleConstructor) {
    MvvmLight::NotificationMessage msg("notification");
    
    EXPECT_EQ(msg.sender(), "");
    EXPECT_EQ(msg.target(), "");
    EXPECT_EQ(msg.notification(), "notification");
}
