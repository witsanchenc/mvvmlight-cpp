#include "MainViewModel.hpp"
#include <iostream>

MainViewModel::MainViewModel() 
    : MvvmLight::ViewModelBase() {
    
    // 初始化按钮命令
    buttonCommand_ = std::make_shared<MvvmLight::RelayCommand>(
        [this]() { onButtonClicked(); },
        [this]() { return !title_.empty(); }
    );
}

void MainViewModel::setTitle(const std::string& title) {
    setProperty(title_, title, "Title");
}

void MainViewModel::setButtonText(const std::string& buttonText) {
    setProperty(buttonText_, buttonText, "ButtonText");
}

void MainViewModel::onButtonClicked() {
    std::cout << "Button clicked! Current title: " << title_ << std::endl;
    
    // 更新标题
    setTitle("Button Clicked at " + std::to_string(time(nullptr)));
    
    // 更新按钮文本
    setButtonText("Clicked!");
    
    // 触发命令状态更新
    buttonCommand_->raiseCanExecuteChanged();
}
