#include "mainwindow.h"
#include "projectSetupDialog.h"
#include "ui_mainwindow.h"
#include "QFileDialog"
#include "QMessageBox"
#include "QDebug"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    qDebug() << "Setting up main window ui...";
    ui->setupUi(this);
    connect(ui->listWidget, &QListWidget::itemDoubleClicked, this, &MainWindow::onListWidgetItemDoubleClicked);
    connect(ui->pushButtonOpenProject, &QPushButton::clicked, this, &MainWindow::onPushButtonOpenProjectClicked);
    connect(ui->pushButtonNewProject, &QPushButton::clicked, this, &MainWindow::onPushButtonNewProjectClicked);
    updateRecentList();
}

void MainWindow::updateRecentList() {
    ProjectManager pm;
    pm.loadRecent();
    for (const ProjectManager::RecentEntry &recent : pm.recentList()) {
        ui->listWidget->addItem(recent.name);
        connect(ui->listWidget, &QListWidget::itemDoubleClicked, this, &MainWindow::onListWidgetItemDoubleClicked);
    }
}

MainWindow::~MainWindow()
{
    qDebug() << "Main window lifetime ends. Deleting ui to free-up the memory...";
    delete ui;
}

void MainWindow::onPushButtonNewProjectClicked()
{
    qDebug() << "pushButtonNewProject was clicked. Prepare and show project setup dialog...";
    ProjectSetupDialog projectSetupDialog(this);
    connect(&projectSetupDialog, &ProjectSetupDialog::projectCreated, this, &MainWindow::openProjectWindow);
    projectSetupDialog.exec();
}

void MainWindow::onPushButtonOpenProjectClicked()
{
    qDebug() << "pushButtonOpenProject was clicked. Prepare and show file dialog"
                " to let user to select project.ferry file...";
    QString path = QFileDialog::getOpenFileUrl(this, tr("Select project JSON file"),
                                               QString(""),tr("Ferry Project JSON"
                                                        " (project.ferry);;"
                                                        " All Files (*/*)")).path();
    qDebug() << "Retrived path from file dialog: " << path;
    openProjectWindow(path);
}

void MainWindow::openProjectWindow(QString &path) {
    qDebug() << "Openning project from " << path;
    if (!projectWindow) {
        // TODO: Pass the path into ProjectWindow to open that project.
        projectWindow = new ProjectWindow(path);
    }
    qDebug() << "Changing window to project window...";
    projectWindow->show();
    close();
}

void MainWindow::onListWidgetItemDoubleClicked(QListWidgetItem *item)
{
    ProjectManager pm;
    pm.loadRecent();
    QString path = pm.recentList().at(ui->listWidget->row(item)).path;
    MainWindow::openProjectWindow(path);
}

