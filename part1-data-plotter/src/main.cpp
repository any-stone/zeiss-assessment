#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.setWindowTitle("Data Plotter");
    window.resize(600, 450);
    window.show();

    return app.exec();
}
