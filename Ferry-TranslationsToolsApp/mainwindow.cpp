#include "mainwindow.h"
#include "projectSetupDialog.h"
#include "ui_mainwindow.h"
#include "QFileDialog"
#include "QMessageBox"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButtonOpenProject, &QPushButton::clicked, this, &MainWindow::onPushButtonOpenProjectClicked);
    connect(ui->pushButtonNewProject, &QPushButton::clicked, this, &MainWindow::onPushButtonNewProjectClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onPushButtonNewProjectClicked()
{
    ProjectSetupDialog projectSetupDialog(this);
    connect(&projectSetupDialog, &ProjectSetupDialog::projectCreated, this, &MainWindow::openProjectWindow);
    projectSetupDialog.exec();
}

void MainWindow::onPushButtonOpenProjectClicked()
{
    QString path = QFileDialog::getOpenFileUrl(this, tr("Select project JSON file"),
                                               QString(""),tr("Ferry Project JSON"
                                                        " (project.ferry);;"
                                                        " All Files (*/*)")).path();
    openProjectWindow(path);
}

void MainWindow::openProjectWindow(QString &path) {
    if (!projectWindow) {
        // TODO: Pass the path into ProjectWindow to open that project.
        projectWindow = new ProjectWindow(path);
    }
    projectWindow->show();
    close();
}
