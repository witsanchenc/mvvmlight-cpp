#pragma once
#include "../events/Event.hpp"
#include "../events/PropertyChangedEventArgs.hpp"
#include <string>

namespace MvvmLight {

/**
 * @brief 可观察对象基类
 * 
 * 提供属性变更通知功能，类似于C#的INotifyPropertyChanged接口
 */
class ObservableObject {
public:
    using PropertyChangedEventHandler = std::function<void(const PropertyChangedEventArgs&)>;
    
    virtual ~ObservableObject() = default;
    
    /**
     * @brief 获取属性变更事件
     * @return 属性变更事件的引用
     */
    Event<PropertyChangedEventArgs>& propertyChanged() {
        return propertyChanged_;
    }
    
    /**
     * @brief 获取属性变更事件（const版本）
     * @return 属性变更事件的只读引用
     */
    const Event<PropertyChangedEventArgs>& propertyChanged() const {
        return propertyChanged_;
    }
    
    /**
     * @brief 设置属性值并触发变更通知
     * 
     * @tparam T 属性类型
     * @param field 属性字段引用
     * @param value 新值
     * @param propertyName 属性名称
     * @return 如果值发生变更返回true，否则返回false
     */
    template<typename T>
    bool setProperty(T& field, const T& value, const std::string& propertyName) {
        if (field != value) {
            field = value;
            raisePropertyChanged(propertyName);
            return true;
        }
        return false;
    }
    
    /**
     * @brief 触发属性变更事件
     * @param propertyName 发生变更的属性名称
     */
    void raisePropertyChanged(const std::string& propertyName) {
        PropertyChangedEventArgs args(propertyName);
        propertyChangedInvoker_(args);
    }

protected:
    // 属性变更事件
    Event<PropertyChangedEventArgs> propertyChanged_;
    
    // 事件调用器 - 只有派生类可以调用
    EventInvoker<PropertyChangedEventArgs> propertyChangedInvoker_{propertyChanged_};
};

} // namespace MvvmLight
