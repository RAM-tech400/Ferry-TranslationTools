#include "projectwindow.h"
#include "ui_projectwindow.h"

#include <Utils.h>

ProjectWindow::ProjectWindow(QString path, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ProjectWindow)
    , path(path)
{
    qDebug() << "Setting up project window ui...";
    ui->setupUi(this);
    initProject();
}

void ProjectWindow::initProject() {
    qDebug() << "[ProjectWindow.initProject] Initializing project from: " << path;
    QString error;
    if (!projectManager.openProject(path, &error)) {
        qCritical() << "Cannot initialize project. Error: " << error;
        return;
    }
    setWindowTitle(projectManager.current()->name());
    ui->labelProjectName->setText(projectManager.current()->name());
    updateProjectStatText();
    // TODO: Impelment project overall progress.
}

void ProjectWindow::updateProjectStatText () {
    QJsonArray langArray = languagesJsonToList(":/data/languages.json");
    QJsonObject langObj = getLanguageFromCode(langArray, projectManager.current()->sourceLanguageCode());
    QString langDisplayText = makeLanguageDisplayText(langObj.toVariantMap());
    // TODO: Parse file types in more readable format. Such `.txt` to `Plain Text file`.
    QString fileType = QFileInfo(projectManager.current()->sourceFilePath()).fileName().split('.').last();
    int itemsCount = 0;
    QString separator = " \u2022 "; // \\u2022 = '•';
    QString statText = langDisplayText + separator + fileType + separator + QString::number(itemsCount);
    ui->labelProjectInfo->setText(statText);
}

ProjectWindow::~ProjectWindow()
{
    qDebug() << "Project window lifetime ends. Deleting ui to free-up the memory...";
    delete ui;
}
