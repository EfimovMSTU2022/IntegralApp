#ifndef FUNCTIONSWINDOW_H
#define FUNCTIONSWINDOW_H

#include <QDialog>

namespace Ui {
class functionsWindow;
}

class functionsWindow : public QDialog
{
    Q_OBJECT

public:
    explicit functionsWindow(QWidget *parent = nullptr);
    ~functionsWindow();

private:
    Ui::functionsWindow *ui;
};

#endif // FUNCTIONSWINDOW_H
