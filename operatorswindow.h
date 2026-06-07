#ifndef OPERATORSWINDOW_H
#define OPERATORSWINDOW_H

#include <QDialog>

namespace Ui {
class operatorsWindow;
}

class operatorsWindow : public QDialog
{
    Q_OBJECT

public:
    explicit operatorsWindow(QWidget *parent = nullptr);
    ~operatorsWindow();

private:
    Ui::operatorsWindow *ui;
};

#endif // OPERATORSWINDOW_H
