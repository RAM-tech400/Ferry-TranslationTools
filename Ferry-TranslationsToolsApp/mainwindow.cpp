#include "mainwindow.h"
#include "projectSetupDialog.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButtonNewProject, &QPushButton::clicked, this, &MainWindow::onPushButtonNewProjectClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onPushButtonNewProjectClicked()
{
    ProjectSetupDialog projectSetupDialog(this);
    projectSetupDialog.exec();
}
