#include "MainWindow.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QApplication>
#include <iostream>

MainWindow::MainWindow(QWidget* parent) 
    : QMainWindow(parent) {
    
    setupUI();
    setupBindings();
}

void MainWindow::setupUI() {
    // 创建中央部件
    centralWidget_ = new QWidget(this);
    setCentralWidget(centralWidget_);
    
    // 创建布局
    mainLayout_ = new QVBoxLayout(centralWidget_);
    
    // 创建控件
    titleLabel_ = new QLabel("Hello CppMvvm!", this);
    titleLabel_->setAlignment(Qt::AlignCenter);
    titleLabel_->setStyleSheet("font-size: 18px; font-weight: bold; margin: 10px;");
    
    button_ = new QPushButton("Click Me", this);
    button_->setMinimumHeight(40);
    button_->setStyleSheet("font-size: 14px; padding: 5px;");
    
    statusLabel_ = new QLabel("Ready", this);
    statusLabel_->setAlignment(Qt::AlignCenter);
    statusLabel_->setStyleSheet("color: gray; margin: 5px;");
    
    // 添加到布局
    mainLayout_->addWidget(titleLabel_);
    mainLayout_->addWidget(button_);
    mainLayout_->addWidget(statusLabel_);
    
    // 设置窗口属性
    setWindowTitle("CppMvvm Example");
    setMinimumSize(300, 200);
    resize(400, 250);
}

void MainWindow::setupBindings() {
    // 创建ViewModel
    viewModel_ = std::make_shared<MainViewModel>();
    
    // 订阅属性变更事件
    viewModel_->propertyChanged() += 
        [this](const MvvmLight::PropertyChangedEventArgs& e) {
            onPropertyChanged(e);
        };
    
    // 绑定按钮点击事件
    connect(button_, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    
    // 初始化UI状态
    onPropertyChanged(MvvmLight::PropertyChangedEventArgs("Title"));
    onPropertyChanged(MvvmLight::PropertyChangedEventArgs("ButtonText"));
}

void MainWindow::onPropertyChanged(const MvvmLight::PropertyChangedEventArgs& e) {
    if (e.propertyName() == "Title") {
        titleLabel_->setText(QString::fromStdString(viewModel_->title()));
        setWindowTitle(QString::fromStdString(viewModel_->title()));
    } else if (e.propertyName() == "ButtonText") {
        button_->setText(QString::fromStdString(viewModel_->buttonText()));
    }
}

void MainWindow::onButtonClicked() {
    std::cout << "UI Button clicked!" << std::endl;
    statusLabel_->setText("Processing...");
    
    // 执行ViewModel命令
    if (viewModel_->buttonCommand()->canExecute()) {
        viewModel_->buttonCommand()->execute();
        statusLabel_->setText("Command executed successfully!");
    } else {
        statusLabel_->setText("Command cannot be executed!");
    }
}
