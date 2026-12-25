#include "Window.h"
#include <QApplication>

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("HardwareInfo");
    QApplication::setStyle("Fusion");
    ui::Window window;
    window.show();
    window.refresh();
    return app.exec();
}
