#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <filesystem>
#include <set>
#include <string>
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
    struct ParsedPaths {
        // [категория, вектор путей<fs::path>] — тот же формат, что и в main.cpp
        std::unordered_map<std::string, std::vector<std::filesystem::path>> all_categories;
        std::set<std::string> categories_keys;
    };

    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_loadPathsButton_clicked();
    void on_previewButton_clicked();
    void on_launchButton_clicked();
    void on_addPathButton_clicked();
    void on_clearPathsButton_clicked();

private:
    // Загрузка путей по тому же сценарию, что и шаги [1/4] и [2/4] в main.cpp
    void loadPathsFromSource();
    // Загрузка содержимого URL через Qt Network (аналог RequestWorker::DownloadContent)
    bool downloadContent(const QString &url, QString &content) const;

    // Чтение/отображение списка путей в левом текстовом поле
    ParsedPaths parsePathsFromEditor() const;
    void renderPaths(const ParsedPaths &paths);

    void appendLog(const QString &line);
    void setBusy(bool busy);

    bool busy = false;
    std::vector<std::filesystem::path> externList;
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
