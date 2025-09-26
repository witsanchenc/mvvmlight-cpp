# 查找测试框架
find_package(GTest REQUIRED)

# 事件系统测试
add_executable(test_events
    test_events.cpp
)

target_link_libraries(test_events 
    cppmvvm 
    GTest::gtest 
    GTest::gtest_main
)

# 命令系统测试
add_executable(test_commands
    test_commands.cpp
)

target_link_libraries(test_commands 
    cppmvvm 
    GTest::gtest 
    GTest::gtest_main
)

# 消息传递测试
add_executable(test_messaging
    test_messaging.cpp
)

target_link_libraries(test_messaging 
    cppmvvm 
    GTest::gtest 
    GTest::gtest_main
)

# 添加测试
add_test(NAME EventsTest COMMAND test_events)
add_test(NAME CommandsTest COMMAND test_commands)
add_test(NAME MessagingTest COMMAND test_messaging)
