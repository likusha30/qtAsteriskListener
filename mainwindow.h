#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "timepopup.h"

#include <QMainWindow>
#include <QSystemTrayIcon>

#include <QtWebSockets>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;
    void changeEvent(QEvent *event) override;
    // WebSocket event handlers
    void onWebSocketConnected();
    void onWebSocketDisconnected();
    void onWebSocketError(const QString &errorString);
    void onWebSocketTextMessageReceived(const QString &message);

private slots:
    void iconActivated(QSystemTrayIcon::ActivationReason reason);
    void showWindow();
    void quitApplication();

    // Popup timer handlers
    void showTimePopup();
    void hideTimePopup();

private:
    void createTrayIcon();
    void createActions();
    void setVisible(bool visible) override;

    Ui::MainWindow *ui;

    QAction *minimizeAction;
    QAction *maximizeAction;
    QAction *restoreAction;
    QAction *quitAction;

    QSystemTrayIcon *trayIcon;
    QMenu *trayIconMenu;

    QWebSocket webSocket;

    // Popup timers and window
    QTimer *popupTimer;
    QTimer *hideTimer;
    TimePopup *timePopup;
};
#endif // MAINWINDOW_H
