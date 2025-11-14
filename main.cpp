#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QFont windowsFont("Segoe UI", 10);
    a.setFont(windowsFont);

    MainWindow w;
    w.show();
    w.resize(500, 300);

    return a.exec();
}
