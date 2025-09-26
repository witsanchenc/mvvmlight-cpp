#include "MessagingWindow.hpp"
#include <QApplication>

MessagingWindow::MessagingWindow(QWidget* parent) 
    : QMainWindow(parent) {
    
    setupUI();
    setupBindings();
}

MessagingWindow::~MessagingWindow() {
    // 析构函数
}

void MessagingWindow::setupUI() {
    auto centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    auto layout = new QVBoxLayout(centralWidget);
    
    // 标题
    auto titleLabel = new QLabel("Message Bus Example", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; margin: 10px;");
    layout->addWidget(titleLabel);
    
    // 消息输入
    auto inputLayout = new QHBoxLayout();
    messageInput_ = new QLineEdit(this);
    messageInput_->setPlaceholderText("Enter message...");
    inputLayout->addWidget(messageInput_);
    
    sendButton_ = new QPushButton("Send", this);
    inputLayout->addWidget(sendButton_);
    layout->addLayout(inputLayout);
    
    // 消息显示
    messagesDisplay_ = new QTextEdit(this);
    messagesDisplay_->setReadOnly(true);
    messagesDisplay_->setMaximumHeight(200);
    layout->addWidget(messagesDisplay_);
    
    // 清除按钮
    clearButton_ = new QPushButton("Clear Messages", this);
    layout->addWidget(clearButton_);
    
    setWindowTitle("CppMvvm Messaging Example");
    setMinimumSize(400, 300);
    resize(500, 400);
}

void MessagingWindow::setupBindings() {
    viewModel_ = std::make_shared<MessagingViewModel>();
    
    // 订阅属性变更
    viewModel_->propertyChanged() += 
        [this](const MvvmLight::PropertyChangedEventArgs& e) {
            onPropertyChanged(e);
        };
    
    // 绑定按钮事件
    connect(sendButton_, &QPushButton::clicked, this, &MessagingWindow::onSendClicked);
    connect(clearButton_, &QPushButton::clicked, this, &MessagingWindow::onClearClicked);
    
    // 绑定输入框事件
    connect(messageInput_, &QLineEdit::textChanged, [this](const QString& text) {
        viewModel_->setCurrentMessage(text.toStdString());
    });
    
    connect(messageInput_, &QLineEdit::returnPressed, this, &MessagingWindow::onSendClicked);
}

void MessagingWindow::onPropertyChanged(const MvvmLight::PropertyChangedEventArgs& e) {
    if (e.propertyName() == "CurrentMessage") {
        messageInput_->setText(QString::fromStdString(viewModel_->currentMessage()));
    } else if (e.propertyName() == "Messages") {
        updateMessagesDisplay();
    }
}

void MessagingWindow::onSendClicked() {
    viewModel_->setCurrentMessage(messageInput_->text().toStdString());
    if (viewModel_->sendCommand()->canExecute()) {
        viewModel_->sendCommand()->execute();
    }
}

void MessagingWindow::onClearClicked() {
    if (viewModel_->clearCommand()->canExecute()) {
        viewModel_->clearCommand()->execute();
    }
}

void MessagingWindow::updateMessagesDisplay() {
    QString content;
    for (const auto& message : viewModel_->messages()) {
        content += QString::fromStdString(message) + "\n";
    }
    messagesDisplay_->setPlainText(content);
    
    // 滚动到底部
    auto scrollBar = messagesDisplay_->verticalScrollBar();
    // scrollBar->setValue(scrollBar->maximum());
}
