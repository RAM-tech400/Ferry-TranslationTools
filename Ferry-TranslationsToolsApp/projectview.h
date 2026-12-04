#ifndef PROJECTVIEW_H
#define PROJECTVIEW_H

#include <QMainWindow>

namespace Ui {
class ProjectView;
}

class ProjectView : public QMainWindow
{
    Q_OBJECT

public:
    explicit ProjectView(QWidget *parent = nullptr);
    ~ProjectView();

private:
    Ui::ProjectView *ui;
};

#endif // PROJECTVIEW_H
