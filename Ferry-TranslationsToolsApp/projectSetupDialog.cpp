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
    ui->setupUi(this);
    fillComboBox();
}

ProjectSetupDialog::~ProjectSetupDialog()
{
    delete ui;
}

void ProjectSetupDialog::fillComboBox(){
    const QJsonArray languages = languagesJsonToList(":/data/languages.json");
    ui->comboBoxSelectSourceLanguage->clear();
    for (const QJsonValue &v : languages) {
        QJsonObject obj = v.toObject();
        QString flag = obj.value("flag").toString();
        QString label = obj.value("label").toString();
        QString nativeLabel = obj.value("native_label").toString();
        QString showText = flag + " " + label;
        if(label != nativeLabel) {
            showText += " (" + nativeLabel + ")";
        }
        ui->comboBoxSelectSourceLanguage->addItem(showText);
    }
}

void ProjectSetupDialog::on_buttonBox_accepted()
{
    if (checkValidInputs()) {
        setupProject();
        close();
    } else {
        QMessageBox::warning(this, "Invalid Inputs", "Please fill all the inputs as wanted to continue.");
    }
}

void ProjectSetupDialog::on_pushButtonBrowseProjectPath_clicked()
{
    QString path = QFileDialog::getExistingDirectory(this);
    if (path != QString("")) {
        ui->lineEditProjectPath->setText(path);
    }
}


void ProjectSetupDialog::on_pushButtonBrowseSourceFilePath_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, tr("Select a source file"),
        ui->lineEditProjectPath->text(),
        tr("Plain Text files (*.txt);;XML (*.xml);; CSV (*.csv);; JSON (*.json);;"
            " Subtitle files (*.srt);; All files (*)"));
    if (path != QString("")) {
        ui->lineEditSourceFilePath->setText(path);
    }
}

bool ProjectSetupDialog::checkValidInputs() {
    // TODO: This validation is not complete and need more work.
    // 		 For **ProjectPath** and **SourceFilePath** should check for correct path.
    // 		 this method accepts any text as files path.
    bool isValid = ui->lineEditProjectName->text() != ""
                   && ui->lineEditProjectPath->text() != ""
                   && ui->lineEditSourceFilePath->text() != ""
                   && ui->comboBoxSelectSourceLanguage->currentIndex() > 0;
    return isValid;
}

void ProjectSetupDialog::setupProject() {
    QString error;

    QString projectName = ui->lineEditProjectName->text();
    QString projectPath = ui->lineEditProjectPath->text() + "/project.ferry";
    QString projectSourceFilePath = ui->lineEditSourceFilePath->text();
    QString projectSourceLanguageCode = languagesJsonToList(":/data/languages.json")
                                        .at(ui->comboBoxSelectSourceLanguage->currentIndex())
                                        .toObject().value("language_code").toString();
    ProjectManager pm;
    pm.newProject(projectName, projectPath, &error);
    if (!error.isEmpty())
        std::cerr << QObject::tr("Cannot create new project. Error message: %1").arg(error).toStdString() << "\n";
    pm.current()->setSourceFilePath(projectSourceFilePath);
    pm.current()->setSourceLanguageCode(projectSourceLanguageCode);
    pm.current()->save(&error);
    if (!error.isEmpty())
        std::cerr << QObject::tr("Cannot save project changes. Error message: %1").arg(error).toStdString() << "\n";
    emit projectCreated(projectPath);
}
