#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <JSONworker.hpp>

#include <filesystem>
#include <set>
#include <unordered_map>
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_loadPathsButton_clicked();
    void on_previewButton_clicked();
    void on_launchButton_clicked();
    void on_addPathButton_clicked();
    void on_clearPathsButton_clicked();

private:
    /*Переменная которая хранит значение - была ли нажата какая либо кнопка в окошке после очистки(Qmessagebox);
    В течении сессии пользователь только 1 раз видит сообщение а дальше - нет*/
    bool SiteInformation_ButtonClicked = false;

    // Загрузка путей по тому же сценарию, что и шаги [1/4] и [2/4] в main.cpp
    void loadPathsFromSource();
    // Загрузка содержимого URL через Qt Network (аналог RequestWorker::DownloadContent)
    bool downloadContent(const QString &url, QString &content) const;

    // Чтение/отображение списка путей в левом текстовом поле
    JSONworker::PresetsPathsStruct parsePathsFromEditor() const;
    void renderPaths(const JSONworker::PresetsPathsStruct &paths);

    void appendLog(const QString &line);
    void setBusy(bool busy);

    bool busy = false;
    std::vector<std::filesystem::path> externList;
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
