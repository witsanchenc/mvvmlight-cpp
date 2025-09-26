#pragma once
#include "ObservableObject.hpp"
#include "ICleanup.hpp"
#include "../messaging/IMessageBus.hpp"
#include <memory>

namespace MvvmLight {

/**
 * @brief ViewModel基类
 * 
 * MVVM模式中ViewModel的基类，提供属性通知和消息传递功能
 */
class ViewModelBase : public ObservableObject, public ICleanup {
public:
    /**
     * @brief 构造函数
     * @param messageBus 消息总线，如果为nullptr则使用默认实例
     */
    explicit ViewModelBase(std::shared_ptr<IMessageBus> messageBus = nullptr);
    
    /**
     * @brief 析构函数
     */
    virtual ~ViewModelBase();
    
    /**
     * @brief 清理资源
     * 
     * 重写ICleanup接口，子类可以重写此方法添加额外的清理逻辑
     */
    void cleanup() override;
    
    /**
     * @brief 获取消息总线
     * @return 消息总线共享指针
     */
    std::shared_ptr<IMessageBus> messageBus() const { 
        return messageBus_; 
    }
    
    /**
     * @brief 广播属性变更消息
     * 
     * 通过消息总线广播属性变更消息
     * 
     * @tparam T 属性类型
     * @param oldValue 旧值
     * @param newValue 新值
     * @param propertyName 属性名称
     */
    template<typename T>
    void broadcastPropertyChanged(const T& oldValue, const T& newValue, 
                                 const std::string& propertyName);

protected:
    std::shared_ptr<IMessageBus> messageBus_;
};

} // namespace MvvmLight
