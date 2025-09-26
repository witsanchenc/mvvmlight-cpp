#pragma once
#include "MvvmLight/core/ViewModelBase.hpp"
#include "MvvmLight/commands/RelayCommand.hpp"
#include <string>
#include <memory>

/**
 * @brief 主ViewModel示例
 * 
 * 演示基本的属性通知和命令功能
 */
class MainViewModel : public MvvmLight::ViewModelBase {
public:
    MainViewModel();
    
    /**
     * @brief 获取标题
     * @return 标题字符串
     */
    const std::string& title() const { return title_; }
    
    /**
     * @brief 设置标题
     * @param title 新标题
     */
    void setTitle(const std::string& title);
    
    /**
     * @brief 获取按钮文本
     * @return 按钮文本
     */
    const std::string& buttonText() const { return buttonText_; }
    
    /**
     * @brief 设置按钮文本
     * @param buttonText 新按钮文本
     */
    void setButtonText(const std::string& buttonText);
    
    /**
     * @brief 获取按钮命令
     * @return 按钮命令
     */
    std::shared_ptr<MvvmLight::ICommand> buttonCommand() const { 
        return buttonCommand_; 
    }

private:
    void onButtonClicked();
    
    std::string title_ = "Hello CppMvvm!";
    std::string buttonText_ = "Click Me";
    std::shared_ptr<MvvmLight::ICommand> buttonCommand_;
};
