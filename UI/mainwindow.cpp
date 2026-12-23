#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <Folderworker.hpp>
#include <JSONworker.hpp>
#include <NoInternetPathsList.hpp>

#include <QApplication>
#include <QEventLoop>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QCoreApplication>
#include <QTimer>

#include <exception>

namespace {
    // Те же адреса и константы, что использовались в консольной версии main.cpp
    const QString PresetFileUrlStandart = QStringLiteral(
        "https://raw.githubusercontent.com/SG123it/CacheCleaner/refs/heads/main/dependencies/presets.json");
    const QString ExternListUrlStandart = QStringLiteral(
        "https://raw.githubusercontent.com/SG123it/CacheCleaner/refs/heads/main/dependencies/ExternList.json");
    const std::string NO_INTERNET_KEY = "NO_INTERNET";

    QString programVersion()
    {
        const QString version = QCoreApplication::applicationVersion();
        return version.isEmpty() ? QStringLiteral("ERROR") : version;
    }

    int countPaths(const MainWindow::ParsedPaths &paths)
    {
        int count = 0;
        for (const auto &[category, entries] : paths.all_categories) {
            Q_UNUSED(category);
            count += static_cast<int>(entries.size());
        }
        return count;
    }
} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->mainSplitter->setSizes({620, 360});
    ui->versionLabel->setText(QStringLiteral("v") + programVersion());
    appendLog(QStringLiteral("CacheCleaner v") + programVersion());
    // Заполняем левое поле путями сразу при запуске (шаги [1/4] и [2/4] из main.cpp)
    loadPathsFromSource();
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::downloadContent(const QString &url, QString &content) const
{
    QNetworkAccessManager manager;
    QNetworkReply *reply = manager.get(QNetworkRequest(url));

    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    QTimer repaintTimer;
    repaintTimer.setInterval(100);

    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    connect(&repaintTimer, &QTimer::timeout, []() {
        QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
    });

    timer.start(5000);
    repaintTimer.start();
    loop.exec();
    repaintTimer.stop();

    bool ok = false;
    if (timer.isActive()) { // Ответ пришёл до тайм-аута
        timer.stop();
        if (reply->error() == QNetworkReply::NoError) {
            content = QString::fromUtf8(reply->readAll());
            ok = !content.trimmed().isEmpty();
        }
    } else {
        disconnect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        reply->abort();
        QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
    }
    reply->deleteLater();
    return ok;
}

void MainWindow::loadPathsFromSource()
{
    appendLog(QStringLiteral("Downloading preset file content from repository..."));
    statusBar()->showMessage(QStringLiteral("Loading paths from GitHub..."));
    QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);

    QString presetContent;
    const bool presetOk = downloadContent(PresetFileUrlStandart, presetContent);
    ParsedPaths paths;

    // Шаг [1/4] — получение путей из preset файла (или встроенного списка без интернета)
    if (!presetOk) {
        paths.categories_keys.insert(NO_INTERNET_KEY);
        #if defined(_WIN32)
                for (const auto &el : NoInternetPaths::Win)
                    paths.all_categories[NO_INTERNET_KEY].push_back(std::filesystem::path(el));
        #elif defined(__linux__)
                for (const auto &el : NoInternetPaths::Linux)
                    paths.all_categories[NO_INTERNET_KEY].push_back(std::filesystem::path(el));
        #endif
        appendLog(QStringLiteral("Preset unavailable - using built-in offline paths (NO_INTERNET)."));
    } else {
        try {
            for (const auto &el : JSONworker::get_PresetPaths(presetContent.toStdString())) {
                paths.categories_keys.insert(el.first);
                paths.all_categories[el.first].push_back(el.second);
            }
            appendLog(QStringLiteral("Preset loaded successfully."));
        } catch (const std::exception &e) {
            appendLog(QStringLiteral("Unable to parse preset: ") + QString::fromUtf8(e.what()));
        }
    }

    externList.clear();

    // Шаг [2/4] — Extern list и пользовательские пути из UserPaths.json
    QString externContent;
    if (downloadContent(ExternListUrlStandart, externContent)) {
        try {
            externList = JSONworker::get_ExternListPaths(externContent.toStdString());
        } catch (const std::exception &e) {
            appendLog(QStringLiteral("Unable to parse Extern list: ") + QString::fromUtf8(e.what()));
        }
    } else {
        #if defined(_WIN32)
            for (const auto &el : NoInternetPaths::Win_Extern)
                externList.push_back(std::filesystem::path(el));
        #elif defined(__linux__)
            for (const auto &el : NoInternetPaths::Linux_Extern)
                externList.push_back(std::filesystem::path(el));
        #endif
            appendLog(QStringLiteral("Extern list unavailable - using built-in offline Extern list."));
    }

    try {
        const auto userPaths = JSONworker::get_UserPaths();
        if (!userPaths.empty()) {
            paths.categories_keys.insert("UserPaths");
            for (const auto &el : userPaths)
                paths.all_categories["UserPaths"].push_back(el);
        }
    } catch (...) {
        // Отсутствие UserPaths.json не является ошибкой
    }
    renderPaths(paths);
}

MainWindow::ParsedPaths MainWindow::parsePathsFromEditor() const
{
    ParsedPaths paths;
    std::string current = "Custom";

    const QStringList lines = ui->pathsTextEdit->toPlainText().split('\n');
    for (const QString &rawLine : lines) {
        const QString line = rawLine.trimmed();
        if (line.isEmpty() || line.startsWith('#'))
            continue;

        if (line.startsWith('[') && line.endsWith(']')) {
            const std::string category = line.mid(1, line.size() - 2).trimmed().toStdString();
            if (!category.empty()) {
                current = category;
                paths.categories_keys.insert(current);
            }
            continue;
        }

        const std::filesystem::path path(line.toLocal8Bit().constData());
        if (path.empty())
            continue;
        paths.categories_keys.insert(current);
        paths.all_categories[current].push_back(path);
    }
    return paths;
}

void MainWindow::renderPaths(const ParsedPaths &paths)
{
    QString text;
    text += QStringLiteral("# Paths for CacheCleaner v") + programVersion() + QStringLiteral("\n");
    text += QStringLiteral("# [Category] groups paths; lines starting with '#' are ignored\n\n");

    int count = 0;
    for (const auto &category : paths.categories_keys) {
        text += QStringLiteral("[") + QString::fromStdString(category) + QStringLiteral("]\n");
        const auto it = paths.all_categories.find(category);
        if (it != paths.all_categories.end()) {
            for (const auto &path : it->second) {
                text += QString::fromLocal8Bit(path.string().c_str()) + QStringLiteral("\n");
                ++count;
            }
        }
        text += QStringLiteral("\n");
    }

    ui->pathsTextEdit->setPlainText(text);
    ui->launchButton->setEnabled(count > 0);
    ui->totalSizeLabel->setText(QStringLiteral("—"));
    ui->progressBar->setValue(0);
    statusBar()->showMessage(QStringLiteral("Loaded %1 paths in %2 categories")
                                 .arg(count)
                                 .arg(paths.categories_keys.size()));
}

void MainWindow::appendLog(const QString &line)
{
    ui->logTextEdit->append(line);
}

void MainWindow::setBusy(bool value)
{
    busy = value;
    ui->loadPathsButton->setEnabled(!value);
    ui->previewButton->setEnabled(!value);
    ui->addPathButton->setEnabled(!value);
    ui->clearPathsButton->setEnabled(!value);
    ui->addPathLineEdit->setEnabled(!value);
    ui->pathsTextEdit->setReadOnly(value);
    ui->launchButton->setEnabled(!value && !ui->pathsTextEdit->toPlainText().trimmed().isEmpty());

    if (value)
        QApplication::setOverrideCursor(Qt::WaitCursor);
    else
        QApplication::restoreOverrideCursor();
}

void MainWindow::on_loadPathsButton_clicked()
{
    if (busy)
        return;
    setBusy(true);
    loadPathsFromSource();
    setBusy(false);
}

void MainWindow::on_previewButton_clicked()
{
    if (busy)
        return;

    const ParsedPaths paths = parsePathsFromEditor();
    const int totalCount = countPaths(paths);
    if (totalCount == 0) {
        appendLog(QStringLiteral("No paths to preview."));
        return;
    }

    setBusy(true);
    ui->progressBar->setValue(0);
    appendLog(QStringLiteral("\nPreview of total size:"));

    int totalSize = 0;
    int processed = 0;
    for (const auto &category : paths.categories_keys) {
        const auto it = paths.all_categories.find(category);
        if (it == paths.all_categories.end())
            continue;

        int size = 0; // РњР‘
        for (const auto &path : it->second) {
            try {
                size += static_cast<int>(Folderworker::GetFolderSize(path));
            } catch (const std::exception &e) {
                appendLog(QStringLiteral("  Skip ") + QString::fromLocal8Bit(path.string().c_str())
                          + QStringLiteral(": ") + QString::fromUtf8(e.what()));
            }
            ++processed;
            ui->progressBar->setValue(processed * 100 / totalCount);
            QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
        }
        appendLog(QStringLiteral("Category %1 - %2 MB")
                      .arg(QString::fromStdString(category))
                      .arg(size));
        totalSize += size;
    }

    ui->totalSizeLabel->setText(QStringLiteral("%1 MB").arg(totalSize));
    appendLog(QStringLiteral("\nTotal size: %1 MB").arg(totalSize));
    statusBar()->showMessage(QStringLiteral("Preview complete: %1 MB").arg(totalSize));
    setBusy(false);
}

void MainWindow::on_launchButton_clicked()
{
    if (busy)
        return;

    const ParsedPaths paths = parsePathsFromEditor();
    const int totalCount = countPaths(paths);
    if (totalCount == 0) {
        appendLog(QStringLiteral("No paths to clean."));
        return;
    }

    if (paths.categories_keys.find("UserPaths") != paths.categories_keys.end() && ui->SaveuserpathsCheckBox->isChecked()) {
        bool save_status = JSONworker::set_UserPaths(paths.all_categories.at("UserPaths"));
        
        if (save_status) QMessageBox::information(this, "User paths", "The user paths have been successfully saved.");
        else QMessageBox::warning(this, "User paths", "Unable to save user paths! Something went wrong!");
    }

    if (ui->dryRunCheckBox->isChecked()) {
        appendLog(QStringLiteral("Dry run mode: scanning only, nothing will be deleted."));
        on_previewButton_clicked();
        return;
    }

    const QString question = QStringLiteral("Start cleaning %1 paths in %2 categories?\n\n"
                                            "Files in those folders will be deleted.")
                                            .arg(totalCount)
                                            .arg(paths.categories_keys.size());
    if (QMessageBox::warning(this, QStringLiteral("CacheCleaner - Launch"), question,
                             QMessageBox::Ok | QMessageBox::Cancel, QMessageBox::Cancel)
        != QMessageBox::Ok) {
        return;
    }

    setBusy(true);
    ui->progressBar->setValue(0);

    // Шаг [4/4] — запуск очистки через Folderworker (логика из main.cpp)
    std::vector<std::pair<bool, std::filesystem::path>> all_results;
    int total_removed_mb = 0;
    int processed = 0;
    const bool verbose = ui->verboseCheckBox->isChecked();

    for (const auto &category : paths.categories_keys) {
        const auto it = paths.all_categories.find(category);
        if (it == paths.all_categories.end())
            continue;

        int deleted_mb = 0;
        appendLog(QStringLiteral("\n") + QString::fromStdString(category) + QStringLiteral(" : "));

        for (const auto &path : it->second) {
            try {
                const int before_size = static_cast<int>(Folderworker::GetFolderSize(path));
                auto temp_result = Folderworker::RecursiveFolderDelete(path, externList);
                const int after_size = static_cast<int>(Folderworker::GetFolderSize(path));

                deleted_mb += (before_size - after_size);
                total_removed_mb += (before_size - after_size);
                all_results.insert(all_results.end(), temp_result.begin(), temp_result.end());
            } catch (...) {
                appendLog(QStringLiteral("  Skipped (error): ")
                          + QString::fromLocal8Bit(path.string().c_str()));
            }
            ++processed;
            ui->progressBar->setValue(processed * 100 / totalCount);
            QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
        }
        appendLog(QStringLiteral("Deleted: %1 MB").arg(deleted_mb));
    }

    appendLog(QStringLiteral("\n---------------"));
    appendLog(QStringLiteral("The cleaning has been successfully completed."));
    appendLog(QStringLiteral("Total cleaned: %1 MB").arg(total_removed_mb));

    const unsigned int count = static_cast<unsigned int>(all_results.size());
    if (verbose) {
        appendLog(QStringLiteral("\nVERBOSE RESULT: Total elements - ") + QString::number(count));
        for (unsigned int i = 0; i < count; ++i) {
            appendLog(QStringLiteral("%1 %2 : %3")
                    .arg(i + 1)
                    .arg(all_results[i].first ? QStringLiteral("OK") : QStringLiteral("BAD"))
                    .arg(QString::fromLocal8Bit(all_results[i].second.string().c_str())));
        }
    } else {
        unsigned int OK_count = 0;
        unsigned int BAD_count = 0;
        for (const auto &res : all_results) {
            if (res.first)
                ++OK_count;
            else
                ++BAD_count;
        }
        appendLog(QStringLiteral("\n----------------"));
        appendLog(QStringLiteral("| OK = %1 | BAD = %2").arg(OK_count).arg(BAD_count));
        appendLog(QStringLiteral("----------------"));
        appendLog(QStringLiteral("Enable \"Verbose result\" to see every processed element."));
    }

    ui->totalSizeLabel->setText(QStringLiteral("—"));
    statusBar()->showMessage(QStringLiteral("Cleaning completed: %1 MB removed").arg(total_removed_mb));
    setBusy(false);
}

void MainWindow::on_addPathButton_clicked()
{
    if (busy)
        return;

    const QString path = ui->addPathLineEdit->text().trimmed();
    if (path.isEmpty())
        return;
    else if (!std::filesystem::is_directory(path.toStdString())) {
        QMessageBox::warning(this, QStringLiteral("Path error!"), QStringLiteral("Unable to find path!"));
        return;
    }

    ParsedPaths paths = parsePathsFromEditor();
    paths.categories_keys.insert("UserPaths");
    paths.all_categories["UserPaths"].push_back(std::filesystem::path(path.toLocal8Bit().constData()));
    renderPaths(paths);
    ui->addPathLineEdit->clear();
    statusBar()->showMessage(QStringLiteral("Path added to UserPaths"));
}

void MainWindow::on_clearPathsButton_clicked()
{
    if (busy)
        return;
    
    ui->pathsTextEdit->clear();
    ui->launchButton->setEnabled(false);
    ui->totalSizeLabel->setText(QStringLiteral("—"));
    ui->progressBar->setValue(0);
    statusBar()->showMessage(QStringLiteral("Paths cleared"));
}
