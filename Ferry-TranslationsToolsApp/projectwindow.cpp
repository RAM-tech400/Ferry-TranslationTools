#include "projectwindow.h"
#include "ui_projectwindow.h"

ProjectWindow::ProjectWindow(QString path, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ProjectWindow)
    , path(path)
{
    ui->setupUi(this);
    // TODO: Init project view using recieved path.
}

ProjectWindow::~ProjectWindow()
{
    delete ui;
}
