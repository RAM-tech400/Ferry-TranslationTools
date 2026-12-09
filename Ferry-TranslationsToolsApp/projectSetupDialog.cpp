#include "projectSetupDialog.h"
#include "ui_project_setup_dialog.h"
#include "QFileDialog"
#include "QMessageBox"
#include "iostream"
#include "QJsonParseError"
#include "QJsonDocument"
#include "QJsonArray"
#include "QJsonObject"
#include "ProjectManager.h"
#include "Utils.h"

ProjectSetupDialog::ProjectSetupDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ProjectSetupDialog)
{
    qDebug() << "Setting up ProjectSetupDialog ui...";
    ui->setupUi(this);
    fillComboBox();
}

ProjectSetupDialog::~ProjectSetupDialog()
{
    qDebug() << "ProjectSetupDialog lifetime ends. Deleting ui to free-up the memory...";
    delete ui;
}

void ProjectSetupDialog::fillComboBox(){
    qDebug() << "Filling comboBoxSelectSourceLanguage with :/data/languages.json items...";
    const QJsonArray languages = languagesJsonToList(":/data/languages.json");
    ui->comboBoxSelectSourceLanguage->clear();
    for (const QJsonValue &v : languages) {
        QJsonObject obj = v.toObject();
        QString flag = obj.value("flag").toString();
        QString label = obj.value("label").toString();
        QString nativeLabel = obj.value("native_label").toString();
        qDebug() << "Language Item -> flag: " << flag << ", label: " << label <<
            ", native label: " << nativeLabel;
        QString showText = flag + " " + label;
        if(label != nativeLabel) {
            showText += " (" + nativeLabel + ")";
        }
        qDebug() << "Adding " << showText << " into comboBoxSelectSourceLanguage...";
        ui->comboBoxSelectSourceLanguage->addItem(showText);
    }
}

void ProjectSetupDialog::on_buttonBox_accepted()
{
    qDebug() << "buttonBox was accepted. Checking inputs to setup new project...";
    if (checkValidInputs()) {
        setupProject();
        close();
    } else {
        qWarning() << "Invalid inputs for project setup!";
        QMessageBox::warning(this, "Invalid Inputs", "Please fill all the inputs as wanted to continue.");
    }
}

void ProjectSetupDialog::on_pushButtonBrowseProjectPath_clicked()
{
    qDebug() << "pushButtonBrowseProjectPath was clicked...";
    QString path = QFileDialog::getExistingDirectory(this);
    qDebug() << "Retrived project directory path: " << path;
    if (path != QString("")) {
        ui->lineEditProjectPath->setText(path);
    }
}


void ProjectSetupDialog::on_pushButtonBrowseSourceFilePath_clicked()
{
    qDebug() << "buttonBoxBrowseSourceFilePath was clicked...";
    QString path = QFileDialog::getOpenFileName(this, tr("Select a source file"),
        ui->lineEditProjectPath->text(),
        tr("Plain Text files (*.txt);;XML (*.xml);; CSV (*.csv);; JSON (*.json);;"
            " Subtitle files (*.srt);; All files (*)"));
    qDebug() << "Retrived source file path from file dialog: " << path;
    if (path != QString("")) {
        ui->lineEditSourceFilePath->setText(path);
    }
}

bool ProjectSetupDialog::checkValidInputs() {
    // TODO: This validation is not complete and need more work.
    // 		 For **ProjectPath** and **SourceFilePath** should check for correct path.
    // 		 this method accepts any text as files path.
    qDebug() << "Begin inputs validation...";
    bool isValid = ui->lineEditProjectName->text() != ""
                   && ui->lineEditProjectPath->text() != ""
                   && ui->lineEditSourceFilePath->text() != ""
                   && ui->comboBoxSelectSourceLanguage->currentIndex() > 0;
    qDebug() << "Input validation return with " << isValid;
    return isValid;
}

void ProjectSetupDialog::setupProject() {
    qDebug() << "Setting-up the new project...";
    QString error;

    QString projectName = ui->lineEditProjectName->text();
    QString projectPath = ui->lineEditProjectPath->text() + "/project.ferry";
    QString projectSourceFilePath = ui->lineEditSourceFilePath->text();
    QString projectSourceLanguageCode = languagesJsonToList(":/data/languages.json")
                                        .at(ui->comboBoxSelectSourceLanguage->currentIndex())
                                        .toObject().value("language_code").toString();
    qDebug() << "New project info: name=" << projectName << ", path=" << projectPath
             << ", sourceFilePath=" << projectSourceFilePath << ", sourceLanguageCode=" << projectSourceLanguageCode;
    ProjectManager pm;
    pm.newProject(projectName, projectPath, &error);
    if (!error.isEmpty())
        qCritical() << "Cannot create new project. Error message: " << error;
    pm.current()->setSourceFilePath(projectSourceFilePath);
    pm.current()->setSourceLanguageCode(projectSourceLanguageCode);
    pm.current()->save(&error);
    if (!error.isEmpty())
        qCritical() << "Cannot save project info. Error message:" << error;
    qDebug() << "New project was created successfully. Emitting projectCreated signal...";
    emit projectCreated(projectPath);
}
