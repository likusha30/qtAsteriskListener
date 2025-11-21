#ifndef VRSWEBSOCKETCLIENT_H
#define VRSWEBSOCKETCLIENT_H

#include <QObject>
#include <QWebSocket>

QT_BEGIN_NAMESPACE
namespace Ui {
class VrsWebSocketClient;
}
QT_END_NAMESPACE

class VrsWebSocketClient : public QObject
{
    Q_OBJECT
public:
    explicit VrsWebSocketClient(QObject *parent = nullptr);
    ~VrsWebSocketClient();

signals:
    void receiveMessage(const QString &message);

protected:
    void onWebSocketConnected();
    void onWebSocketDisconnected();
    void onWebSocketError(const QString &errorString);
    void onWebSocketTextMessageReceived(const QString &message);

private:
    QWebSocket *webSocket;
};

#endif // VRSWEBSOCKETCLIENT_H
