#include "MvvmLight/commands/RelayCommand.hpp"

namespace MvvmLight {

RelayCommand::RelayCommand(ExecuteFunction execute, CanExecuteFunction canExecute)
    : executeFunc_(execute), canExecuteFunc_(canExecute) {
}

bool RelayCommand::canExecute() const {
    return canExecuteFunc_ ? canExecuteFunc_() : true;
}

void RelayCommand::execute() {
    if (canExecute() && executeFunc_) {
        executeFunc_();
    }
}

const Event<EventArgs>& RelayCommand::canExecuteChanged() const {
    return canExecuteChanged_;
}

void RelayCommand::raiseCanExecuteChanged() {
    EventArgs args;
    canExecuteChangedInvoker_(args);
}

} // namespace MvvmLight
