#include "mainwindow.h"

#include <QApplication>
#include <QIcon>
#include <QLockFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QLockFile lockFile(QDir::temp().absoluteFilePath("vrsCallListener.lock"));

    if (!lockFile.tryLock(100))
    {
        return 1;
    }

    QApplication::setOrganizationName("vysota-rs");
    QApplication::setApplicationName("vrsCallListener");

    // Проверяем, поддерживается ли системный трей
    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        // Если системный трей не поддерживается, показываем окно
        MainWindow w;
        w.show();
        return a.exec();
    }

    // Если системный трей поддерживается, создаем окно, но не показываем его
    MainWindow w;
    // Приложение будет свернуто в трей при запуске
    // w.show(); // Не показываем окно при запуске

    return a.exec();
}
