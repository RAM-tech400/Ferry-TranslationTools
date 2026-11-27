#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName("RezaAlimohammadi");
    QCoreApplication::setApplicationName("Ferry");
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
