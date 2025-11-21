#ifndef CALLPOPUP_H
#define CALLPOPUP_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class CallPopup;
}
QT_END_NAMESPACE

class CallPopup : public QWidget
{
    Q_OBJECT

public:
    explicit CallPopup(QWidget *parent = nullptr);
    ~CallPopup();
    void onCallStart(const QString &message);

private:
    Ui::CallPopup *ui;
};

#endif // CALLPOPUP_H
