#pragma once
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QScrollArea>
#include <memory>
#include "MessagingViewModel.hpp"

/**
 * @brief 消息传递示例窗口
 * 
 * 演示消息传递系统的使用
 */
class MessagingWindow : public QMainWindow {
    Q_OBJECT
    
public:
    explicit MessagingWindow(QWidget* parent = nullptr);
    ~MessagingWindow();

private slots:
    void onPropertyChanged(const MvvmLight::PropertyChangedEventArgs& e);
    void onSendClicked();
    void onClearClicked();

private:
    void setupUI();
    void setupBindings();
    void updateMessagesDisplay();
    
    // UI控件
    QLineEdit* messageInput_;
    QPushButton* sendButton_;
    QPushButton* clearButton_;
    QTextEdit* messagesDisplay_;
    
    // ViewModel
    std::shared_ptr<MessagingViewModel> viewModel_;
};
