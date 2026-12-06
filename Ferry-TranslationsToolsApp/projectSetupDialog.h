#ifndef PROJECTSETUPDIALOG_H
#define PROJECTSETUPDIALOG_H

#include <QDialog>

namespace Ui {
class ProjectSetupDialog;
}

class ProjectSetupDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProjectSetupDialog(QWidget *parent = nullptr);
    ~ProjectSetupDialog();

signals:
    void projectCreated(QString &path);

private slots:
    void on_pushButtonBrowseProjectPath_clicked();

    void on_pushButtonBrowseSourceFilePath_clicked();

    void on_buttonBox_accepted();

private:
    bool checkValidInputs();

    void setupProject();

    Ui::ProjectSetupDialog *ui;
    void fillComboBox();
};

#endif // PROJECTSETUPDIALOG_H
