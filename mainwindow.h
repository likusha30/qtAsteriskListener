#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "callPopup.h"
#include "vrswebsocketclient.h"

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

private slots:
    void iconActivated(QSystemTrayIcon::ActivationReason reason);
    void showWindow();
    void quitApplication();
    void callMessageReceived(const QString &message);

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
    VrsWebSocketClient *client;
    CallPopup *callPopup;
};
#endif // MAINWINDOW_H
