cmake_minimum_required(VERSION 3.16)
project(cppmvvm VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含目录
include_directories(include)

# 查找Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Widgets)

# 源文件
set(SOURCES
    src/core/ViewModelBase.cpp
    src/commands/RelayCommand.cpp
    src/messaging/MessageBus.cpp
)

# 头文件
set(HEADERS
    include/MvvmLight/events/EventArgs.hpp
    include/MvvmLight/events/Event.hpp
    include/MvvmLight/events/Delegate.hpp
    include/MvvmLight/events/PropertyChangedEventArgs.hpp
    include/MvvmLight/core/ObservableObject.hpp
    include/MvvmLight/core/ViewModelBase.hpp
    include/MvvmLight/core/ICleanup.hpp
    include/MvvmLight/commands/ICommand.hpp
    include/MvvmLight/commands/RelayCommand.hpp
    include/MvvmLight/commands/RelayCommandGeneric.hpp
    include/MvvmLight/messaging/IMessageBus.hpp
    include/MvvmLight/messaging/MessageBus.hpp
    include/MvvmLight/messaging/MessageBase.hpp
    include/MvvmLight/messaging/NotificationMessage.hpp
    include/MvvmLight/messaging/PropertyChangedMessage.hpp
    include/MvvmLight/messaging/GenericMessage.hpp
    include/MvvmLight/helpers/WeakFunction.hpp
    include/MvvmLight/helpers/TypeTraits.hpp
)

# 创建库
add_library(cppmvvm STATIC ${SOURCES} ${HEADERS})

# 链接Qt5
target_link_libraries(cppmvvm Qt5::Core Qt5::Widgets)

# 设置输出目录
set_target_properties(cppmvvm PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 示例
add_subdirectory(examples)

# # 测试
# enable_testing()
# add_subdirectory(tests)
