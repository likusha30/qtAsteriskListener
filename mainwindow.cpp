#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QApplication>
#include <QCloseEvent>
#include <QMenu>
#include <QMessageBox>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), webSocket("exxxxx.com", QWebSocketProtocol::VersionLatest, this) {
    ui->setupUi(this);

    createActions();
    createTrayIcon();

    connect(trayIcon, &QSystemTrayIcon::activated, this, &MainWindow::iconActivated);

    // Initialize WebSocket connection
    connect(&webSocket, &QWebSocket::connected, this, &MainWindow::onWebSocketConnected);
    connect(&webSocket, &QWebSocket::disconnected, this, &MainWindow::onWebSocketDisconnected);
    connect(&webSocket, &QWebSocket::textMessageReceived, this, &MainWindow::onWebSocketTextMessageReceived);

    // Connect to WebSocket server
    webSocket.open(QUrl(QStringLiteral("wss://echo.websocket.org")));
    qDebug() << "WebSocket opened";

    // Initialize popup timers
    popupTimer = new QTimer(this);
    hideTimer = new QTimer(this);
    timePopup = new TimePopup(nullptr);

    connect(popupTimer, &QTimer::timeout, this, &MainWindow::showTimePopup);
    connect(hideTimer, &QTimer::timeout, this, &MainWindow::hideTimePopup);

    // Start popup timer to show popup every minute (60000 ms)
    popupTimer->start(10000);

    trayIcon->show();
}

MainWindow::~MainWindow() {
    // Hide the time popup if it's visible
    if (timePopup) {
        timePopup->hide();
    }
    webSocket.close();
    delete webSocket;
    delete ui;
}

void MainWindow::onWebSocketConnected() {
    qDebug() << "WebSocket connected";
    webSocket.sendTextMessage(QStringLiteral("hello"));}

void MainWindow::onWebSocketDisconnected() {
    qDebug() << "WebSocket disconnected";
    // Attempt to reconnect after a delay
    // QTimer::singleShot(5000, [this]() {
    //     webSocket->open(QUrl(QStringLiteral("ws://localhost:9999")));
    // });
}

void MainWindow::onWebSocketError(const QString &errorString) {
    qDebug() << "WebSocket error:" << errorString;
}

void MainWindow::onWebSocketTextMessageReceived(const QString &message) {
    qDebug() << "WebSocket message received:" << message;
}

void MainWindow::showTimePopup() {
    timePopup->showTime();
    // Start hide timer to hide popup after 10 seconds (10000 ms)
    hideTimer->start(3000);
}

void MainWindow::hideTimePopup() {
    timePopup->hide();
    // Stop the hide timer
    hideTimer->stop();
}

void MainWindow::setVisible(bool visible) {
    // При сворачивании окна в трей
    if (!visible && trayIcon->isVisible()) {
        hide();
        return;
    }
    QMainWindow::setVisible(visible);
}

void MainWindow::closeEvent(QCloseEvent *event) {
    if (trayIcon->isVisible()) {
        QMessageBox::information(this, tr("Systray"),
                                 tr("The program will keep running in the "
                                    "system tray. To terminate the program, "
                                    "choose <b>Quit</b> in the context menu "
                                    "of the system tray entry."));
        hide();
        event->ignore();
    } else {
        QMainWindow::closeEvent(event);
    }
}

void MainWindow::changeEvent(QEvent *event) {
    if (event->type() == QEvent::WindowStateChange) {
        // При сворачивании окна в трей
        if (isMinimized() && trayIcon->isVisible()) {
            hide();
            event->ignore();
        }
    }
    QMainWindow::changeEvent(event);
}

void MainWindow::iconActivated(QSystemTrayIcon::ActivationReason reason) {
    switch (reason) {
    case QSystemTrayIcon::Trigger:
    case QSystemTrayIcon::DoubleClick:
        // Не показываем окно при нажатии на иконку
        break;
    case QSystemTrayIcon::MiddleClick:
        // Можно добавить обработку средней кнопки мыши
        break;
    default:;
    }
}

void MainWindow::showWindow() {
    showNormal();
    raise();
    activateWindow();
}

void MainWindow::quitApplication() { QApplication::quit(); }

void MainWindow::createActions() {
    quitAction = new QAction(tr("&Quit"), this);
    connect(quitAction, &QAction::triggered, this, &MainWindow::quitApplication);

    restoreAction = new QAction(tr("&Restore"), this);
    connect(restoreAction, &QAction::triggered, this, &MainWindow::showWindow);

    minimizeAction = new QAction(tr("&Minimize"), this);
    connect(minimizeAction, &QAction::triggered, this, &QWidget::hide);
}

void MainWindow::createTrayIcon() {
    trayIconMenu = new QMenu(this);
    trayIconMenu->addAction(minimizeAction);
    trayIconMenu->addAction(restoreAction);
    trayIconMenu->addSeparator();
    trayIconMenu->addAction(quitAction);

    trayIcon = new QSystemTrayIcon(this);
    trayIcon->setContextMenu(trayIconMenu);
    trayIcon->setIcon(QIcon(":/icons/phone_green.png"));
}
