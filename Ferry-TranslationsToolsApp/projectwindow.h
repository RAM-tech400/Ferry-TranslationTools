#ifndef PROJECTWINDOW_H
#define PROJECTWINDOW_H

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
    Ui::ProjectWindow *ui;
    QString path;
};

#endif // PROJECTWINDOW_H
