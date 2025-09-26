#pragma once
#include <type_traits>
#include <string>

namespace MvvmLight {

/**
 * @brief 类型特征工具类
 * 
 * 提供类型检查和转换的辅助功能
 */
class TypeTraits {
public:
    /**
     * @brief 获取类型名称
     * @tparam T 类型
     * @return 类型名称字符串
     */
    template<typename T>
    static std::string getTypeName() {
        return typeid(T).name();
    }
    
    /**
     * @brief 检查类型是否为可调用对象
     * @tparam T 类型
     * @return 如果是可调用对象返回true
     */
    template<typename T>
    static constexpr bool isCallable() {
        return std::is_function_v<T> || 
               std::is_member_function_pointer_v<T> ||
               std::is_function_object_v<T>;
    }
    
    /**
     * @brief 检查类型是否为智能指针
     * @tparam T 类型
     * @return 如果是智能指针返回true
     */
    template<typename T>
    static constexpr bool isSmartPointer() {
        return std::is_same_v<T, std::shared_ptr<typename T::element_type>> ||
               std::is_same_v<T, std::unique_ptr<typename T::element_type>> ||
               std::is_same_v<T, std::weak_ptr<typename T::element_type>>;
    }
    
    /**
     * @brief 检查类型是否为字符串类型
     * @tparam T 类型
     * @return 如果是字符串类型返回true
     */
    template<typename T>
    static constexpr bool isString() {
        return std::is_same_v<T, std::string> ||
               std::is_same_v<T, const char*> ||
               std::is_same_v<T, char*>;
    }
};

} // namespace MvvmLight
