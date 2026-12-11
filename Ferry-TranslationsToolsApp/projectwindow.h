#ifndef PROJECTWINDOW_H
#define PROJECTWINDOW_H

#include "ProjectManager.h"
#include <QMainWindow>

namespace Ui {
class ProjectWindow;
}

class ProjectWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ProjectWindow(QString path, QWidget *parent = nullptr);
    ~ProjectWindow();

private:
    void initProject();
    void updateProjectStatText();
    Ui::ProjectWindow *ui;
    QString path;
    ProjectManager projectManager;
};

#endif // PROJECTWINDOW_H
