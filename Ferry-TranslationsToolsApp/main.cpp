#include "mainwindow.h"

#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName("RezaAlimohammadi");
    QCoreApplication::setApplicationName("Ferry");
    QApplication a(argc, argv);
    QApplication::setWindowIcon(QIcon(":/icons/ferry_icon.svg"));
    MainWindow w;
    w.show();
    return QApplication::exec();
}
