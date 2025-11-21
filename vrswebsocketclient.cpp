#include "vrswebsocketclient.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QSettings>

VrsWebSocketClient::VrsWebSocketClient(QObject *parent)
    : QObject{parent}
{
    webSocket = new QWebSocket("vysota-rs.com", QWebSocketProtocol::VersionLatest, this);

    // Initialize WebSocket connection
    connect(webSocket, &QWebSocket::connected, this, &VrsWebSocketClient::onWebSocketConnected);
    connect(webSocket, &QWebSocket::disconnected, this, &VrsWebSocketClient::onWebSocketDisconnected);
    connect(webSocket, &QWebSocket::textMessageReceived, this, &VrsWebSocketClient::onWebSocketTextMessageReceived);

    QSettings* settings = new QSettings("settings.ini", QSettings::IniFormat, this);

    settings->beginGroup("/Server");
    const QString server = settings->value("Server", "localhost").toString();
    const QString extension = settings->value("Extension", "111").toString();
    settings->endGroup();

    const QString connectionString = "ws://" + server + "/api/sip/state/" + extension;
    qDebug() << "WebSocket connectionString " << connectionString;

    // Connect to WebSocket server
    webSocket->open(QUrl(connectionString));
}

VrsWebSocketClient::~VrsWebSocketClient()
{
    webSocket->close();
    delete webSocket;
}


void VrsWebSocketClient::onWebSocketConnected() {
    qDebug() << "WebSocket connected";
}

void VrsWebSocketClient::onWebSocketDisconnected() {
    qDebug() << "WebSocket disconnected";
    // Attempt to reconnect after a delay
    // QTimer::singleShot(5000, [this]() {
    //     webSocket->open(QUrl(QStringLiteral("ws://localhost:9999")));
    // });
}

void VrsWebSocketClient::onWebSocketError(const QString &errorString) {
    qDebug() << "WebSocket error:" << errorString;
}

void VrsWebSocketClient::onWebSocketTextMessageReceived(const QString &message) {
    qDebug() << "Received message:" << message;
    emit receiveMessage(message);
}
