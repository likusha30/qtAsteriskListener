#ifndef TIMEPOPUP_H
#define TIMEPOPUP_H

#include <QWidget>

namespace Ui {
class TimePopup;
}

class TimePopup : public QWidget
{
    Q_OBJECT

public:
    explicit TimePopup(QWidget *parent = nullptr);
    ~TimePopup();
    void showTime();

private:
    Ui::TimePopup *ui;
};

#endif // TIMEPOPUP_H
