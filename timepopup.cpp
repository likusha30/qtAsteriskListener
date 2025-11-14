
#include "timepopup.h"

#include <ui_timepopup.h>
#include <QScreen>

TimePopup::TimePopup(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimePopup)
{
    ui->setupUi(this);
    setWindowFlags(Qt::WindowStaysOnTopHint | Qt::ToolTip | Qt::FramelessWindowHint);

    // Ensure the popup stays on top of all windows
    setWindowModality(Qt::NonModal);
}

TimePopup::~TimePopup()
{
    delete ui;
}

void TimePopup::showTime() {
    ui->dataTelephoneNumber->setText("+79999999999");
    ui->dataCustomer->setText("Оченьььььььь длинная трока       фыфвывфыв фывфывфывфы");
    ui->dataManager->setText("Петров");

    // Position the popup in the bottom right corner
    QRect screenGeometry = QApplication::primaryScreen()->availableGeometry();
    move(screenGeometry.width() - width() - 20,
         screenGeometry.height() - height() - 20);

    setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint | Qt::X11BypassWindowManagerHint);

    // Show the popup
    show();
}
