#include "projectwindow.h"
#include "ui_projectwindow.h"

ProjectWindow::ProjectWindow(QString path, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ProjectWindow)
    , path(path)
{
    qDebug() << "Setting up project window ui...";
    ui->setupUi(this);
    // TODO: Init project view using recieved path.
}

ProjectWindow::~ProjectWindow()
{
    qDebug() << "Project window lifetime ends. Deleting ui to free-up the memory...";
    delete ui;
}
