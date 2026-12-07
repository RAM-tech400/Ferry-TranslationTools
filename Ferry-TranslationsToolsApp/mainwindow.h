#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <projectwindow.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onPushButtonNewProjectClicked();

    void onPushButtonOpenProjectClicked();

private:
    void openProjectWindow(QString &path);

    Ui::MainWindow *ui;
    ProjectWindow *projectWindow = nullptr;
};
#endif // MAINWINDOW_H
