#include "mainwindow.h"

#include <QApplication>

//main.cpp -> mainwindow.cpp -> main.cpp(выход)
// Точка входа приложения: запуск Qt UI, вся логика очистки — в UI/mainwindow.cpp
// и в классах Folderworker / JSONworker / NoInternetPathsList
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("CacheCleaner"));
    QApplication::setApplicationVersion(QStringLiteral(VERSION));

    MainWindow window;
    window.show();

    return QApplication::exec();
}
