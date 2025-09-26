# 基础示例
set(BASIC_SOURCES
    BasicExample/MainViewModel.cpp
    BasicExample/MainWindow.cpp
    BasicExample/main.cpp
)

set(BASIC_HEADERS
    BasicExample/MainViewModel.hpp
    BasicExample/MainWindow.hpp
)

# 使用Qt5的MOC
qt5_wrap_cpp(BASIC_MOC_SOURCES ${BASIC_HEADERS})

add_executable(BasicExample
    ${BASIC_SOURCES}
    ${BASIC_MOC_SOURCES}
)

target_link_libraries(BasicExample cppmvvm Qt5::Core Qt5::Widgets)

# # 命令示例
# add_executable(CommandExample
#     CommandExample/CommandViewModel.hpp
#     CommandExample/CommandWindow.hpp
#     CommandExample/main.cpp
# )

# target_link_libraries(CommandExample cppmvvm Qt6::Core Qt6::Widgets)

# 消息传递示例
set(MESSAGING_SOURCES
    MessagingExample/MessagingViewModel.cpp
    MessagingExample/MessagingWindow.cpp
    MessagingExample/main.cpp
)

set(MESSAGING_HEADERS
    MessagingExample/MessagingViewModel.hpp
    MessagingExample/MessagingWindow.hpp
)

# 使用Qt5的MOC
qt5_wrap_cpp(MESSAGING_MOC_SOURCES ${MESSAGING_HEADERS})

add_executable(MessagingExample
    ${MESSAGING_SOURCES}
    ${MESSAGING_MOC_SOURCES}
)

target_link_libraries(MessagingExample cppmvvm Qt5::Core Qt5::Widgets)
