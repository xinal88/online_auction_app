#include <QApplication>
#include "app_controller.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Create and start application controller
    AppController controller;
    controller.start();
    
    return app.exec();
}
