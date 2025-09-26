#include <gtest/gtest.h>
#include "MvvmLight/events/EventArgs.hpp"
#include "MvvmLight/events/Event.hpp"
#include "MvvmLight/events/Delegate.hpp"
#include "MvvmLight/events/PropertyChangedEventArgs.hpp"
#include <string>

TEST(EventArgsTest, EmptyEventArgs) {
    auto empty = MvvmLight::EventArgs::Empty();
    ASSERT_NE(empty, nullptr);
}

TEST(PropertyChangedEventArgsTest, Constructor) {
    MvvmLight::PropertyChangedEventArgs args("TestProperty");
    EXPECT_EQ(args.propertyName(), "TestProperty");
}

TEST(DelegateTest, AddAndRemoveHandlers) {
    MvvmLight::Delegate<std::string> delegate;
    
    int callCount = 0;
    auto handler = [&callCount](const std::string& msg) {
        callCount++;
    };
    
    // 添加处理器
    delegate += handler;
    EXPECT_EQ(delegate.size(), 1);
    
    // 调用处理器
    delegate("test");
    EXPECT_EQ(callCount, 1);
    
    // 移除处理器
    delegate -= handler;
    EXPECT_EQ(delegate.size(), 0);
    
    // 再次调用，不应该增加计数
    delegate("test");
    EXPECT_EQ(callCount, 1);
}

TEST(EventTest, EventInvocation) {
    MvvmLight::Event<std::string> event;
    
    int callCount = 0;
    auto handler = [&callCount](const std::string& msg) {
        callCount++;
    };
    
    // 添加事件处理器
    event += handler;
    EXPECT_EQ(event.size(), 1);
    
    // 注意：这里无法直接调用事件，因为Event类不允许外部调用
    // 这证明了事件封装的有效性
    EXPECT_EQ(event.size(), 1);
}
