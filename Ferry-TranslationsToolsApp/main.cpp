#include "mainwindow.h"

#include <QApplication>
#include <QIcon>
#include <QDebug>

int main(int argc, char *argv[])
{
    qDebug() << "Setting the application and organization names...";
    QCoreApplication::setOrganizationName("RezaAlimohammadi");
    QCoreApplication::setApplicationName("Ferry");
    qDebug() << "Initializing application with argc=" << argc << " and argv=" << argv;
    QApplication a(argc, argv);
    qDebug() << "Setting application window icon with :/icons/ferry_icon.svg";
    QApplication::setWindowIcon(QIcon(":/icons/ferry_icon.svg"));
    qDebug() << "Prepare and show the main window...";
    MainWindow w;
    w.show();
    qDebug() << "Executing application...";
    return QApplication::exec();
}
