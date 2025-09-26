#include <gtest/gtest.h>
#include "MvvmLight/commands/ICommand.hpp"
#include "MvvmLight/commands/RelayCommand.hpp"
#include "MvvmLight/commands/RelayCommandGeneric.hpp"
#include <memory>

TEST(RelayCommandTest, BasicExecution) {
    int executeCount = 0;
    auto command = std::make_shared<MvvmLight::RelayCommand>(
        [&executeCount]() { executeCount++; }
    );
    
    EXPECT_TRUE(command->canExecute());
    command->execute();
    EXPECT_EQ(executeCount, 1);
}

TEST(RelayCommandTest, CanExecuteFunction) {
    bool canExecute = false;
    int executeCount = 0;
    
    auto command = std::make_shared<MvvmLight::RelayCommand>(
        [&executeCount]() { executeCount++; },
        [&canExecute]() { return canExecute; }
    );
    
    // 初始状态不能执行
    EXPECT_FALSE(command->canExecute());
    
    // 改变状态
    canExecute = true;
    EXPECT_TRUE(command->canExecute());
    
    // 执行命令
    command->execute();
    EXPECT_EQ(executeCount, 1);
}

TEST(RelayCommandGenericTest, ParameterizedCommand) {
    int executeCount = 0;
    int lastValue = 0;
    
    auto command = std::make_shared<MvvmLight::RelayCommandGeneric<int>>(
        [&executeCount, &lastValue](int value) { 
            executeCount++; 
            lastValue = value;
        }
    );
    
    EXPECT_TRUE(command->canExecute(42));
    command->execute(42);
    EXPECT_EQ(executeCount, 1);
    EXPECT_EQ(lastValue, 42);
}

TEST(RelayCommandGenericTest, CanExecuteWithParameter) {
    auto command = std::make_shared<MvvmLight::RelayCommandGeneric<int>>(
        [](int value) { /* do nothing */ },
        [](int value) { return value > 0; }
    );
    
    EXPECT_TRUE(command->canExecute(5));
    EXPECT_FALSE(command->canExecute(-1));
    EXPECT_FALSE(command->canExecute(0));
}
