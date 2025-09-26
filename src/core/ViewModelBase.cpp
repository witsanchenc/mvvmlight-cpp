#include "MvvmLight/core/ViewModelBase.hpp"
#include "MvvmLight/messaging/MessageBus.hpp"
#include "MvvmLight/messaging/PropertyChangedMessage.hpp"

namespace MvvmLight {

ViewModelBase::ViewModelBase(std::shared_ptr<IMessageBus> messageBus)
    : messageBus_(messageBus ? messageBus : MessageBus::instance()) {
}

ViewModelBase::~ViewModelBase() {
    cleanup();
}

void ViewModelBase::cleanup() {
    // 子类可以重写此方法添加额外的清理逻辑
}

template<typename T>
void ViewModelBase::broadcastPropertyChanged(const T& oldValue, const T& newValue, 
                                           const std::string& propertyName) {
    if (messageBus_) {
        PropertyChangedMessage<T> message("", propertyName, oldValue, newValue);
        messageBus_->sendMessage(message);
    }
}

} // namespace MvvmLight
