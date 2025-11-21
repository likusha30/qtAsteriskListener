#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QApplication>
#include <QCloseEvent>
#include <QMenu>
#include <QMessageBox>
#include <QIcon>
#include <QJsonDocument>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    callPopup = new CallPopup(nullptr);
    createActions();
    createTrayIcon();

    connect(trayIcon, &QSystemTrayIcon::activated, this, &MainWindow::iconActivated);
    trayIcon->show();

    client = new VrsWebSocketClient(this);
    connect(client, &VrsWebSocketClient::receiveMessage, this, &MainWindow::callMessageReceived);
}

MainWindow::~MainWindow() {
    // Hide the time popup if it's visible
    if (callPopup) {
        callPopup->hide();
    }    
    delete client;
    delete callPopup;
    delete ui;
}

void MainWindow::callMessageReceived(const QString &message) {
    QJsonDocument messageDocument = QJsonDocument::fromJson(message.toUtf8());
    QJsonObject messageJson = messageDocument.object();

    if (messageJson.contains("active")) {
        bool callActive = messageJson["active"].toBool(false);
        if (callActive) {
            callPopup->onCallStart(message);
            return;
        }
    }
    callPopup->hide();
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
