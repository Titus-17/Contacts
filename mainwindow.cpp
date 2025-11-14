#include "mainwindow.h"

#include "contactswidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    ContactsWidget* cw = new ContactsWidget();
    setCentralWidget(cw);
}

