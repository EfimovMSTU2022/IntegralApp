#ifndef METHODSWINDOW_H
#define METHODSWINDOW_H

#include <QDialog>

namespace Ui {
class methodsWindow;
}

class methodsWindow : public QDialog
{
    Q_OBJECT

public:
    explicit methodsWindow(QWidget *parent = nullptr);
    ~methodsWindow();

private:
    Ui::methodsWindow *ui;
};

#endif // METHODSWINDOW_H
