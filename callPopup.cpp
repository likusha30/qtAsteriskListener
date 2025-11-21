
#include "callPopup.h"

#include <ui_callPopup.h>
#include <QScreen>
#include <QJsonDocument>
#include <QJsonObject>

CallPopup::CallPopup(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::CallPopup)
{
    ui->setupUi(this);
    setWindowFlags(Qt::WindowStaysOnTopHint | Qt::ToolTip | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);

    // Ensure the popup stays on top of all windows
    setWindowModality(Qt::NonModal);
}

CallPopup::~CallPopup()
{
    delete ui;
}

void CallPopup::onCallStart(const QString &message) {
    QJsonDocument messageDocument = QJsonDocument::fromJson(message.toUtf8());
    QJsonObject messageJson = messageDocument.object();
    if (messageJson.contains("callerId")) {
        QString callerId = messageJson["callerId"].toString("");
        ui->dataTelephoneNumber->setText(callerId);
    } else {
       ui->dataTelephoneNumber->setText("Номер не определен");
    }
    if (messageJson.contains("callerName")) {
        QString callerName = messageJson["callerName"].toString("");
        ui->dataCustomer->setText(callerName);
    } else {
        ui->dataCustomer->setText("-");
    }
    if (messageJson.contains("callerPerson")) {
        QString callerPerson = messageJson["callerPerson"].toString("");
        ui->dataCustomerPerson->setText(callerPerson);
    } else {
        ui->dataCustomerPerson->setText("-");
    }
    if (messageJson.contains("manager")) {
        QString manager = messageJson["manager"].toString("");
        ui->dataManager->setText(manager);
    } else {
        ui->dataManager->setText("-");
    }

    // Position the popup in the bottom right corner
    QRect screenGeometry = QApplication::primaryScreen()->availableGeometry();
    move(screenGeometry.width() - width() - 20,
         screenGeometry.height() - height() - 20);

    setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint | Qt::X11BypassWindowManagerHint);

    // Show the popup
    show();
}
