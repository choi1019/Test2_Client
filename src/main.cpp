#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("VideoStreamingClient");
    app.setOrganizationName("choi1019");

    MainWindow window;
    window.show();

    return app.exec();
}
