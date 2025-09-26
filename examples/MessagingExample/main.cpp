#include <QApplication>
#include "MessagingWindow.hpp"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    MessagingWindow window;
    window.show();
    
    return app.exec();
}