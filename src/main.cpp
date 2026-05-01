#include <QApplication>
#include "ui/MainWindow.h"

// main.cpp
// --------
// QApplication starts the Qt event loop. The event loop waits for user actions
// such as clicks, slider changes, repaint requests, and window events. The app
// stays open until the main window is closed.

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
