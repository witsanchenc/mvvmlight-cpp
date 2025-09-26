#pragma once
#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <memory>
#include "MainViewModel.hpp"

/**
 * @brief 主窗口类
 * 
 * 演示Qt与C++ MVVM框架的集成
 */
class MainWindow : public QMainWindow {
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget* parent = nullptr);
    
private slots:
    void onPropertyChanged(const MvvmLight::PropertyChangedEventArgs& e);
    void onButtonClicked();
    
private:
    void setupUI();
    void setupBindings();
    
    // UI控件
    QWidget* centralWidget_;
    QVBoxLayout* mainLayout_;
    QLabel* titleLabel_;
    QPushButton* button_;
    QLabel* statusLabel_;
    
    // ViewModel
    std::shared_ptr<MainViewModel> viewModel_;
};
