#ifndef UPDATER_H
#define UPDATER_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class updater;
}
QT_END_NAMESPACE

class updater : public QMainWindow
{
    Q_OBJECT

public:
    explicit updater(QWidget *parent = nullptr);
    ~updater() override;

private:
    Ui::updater *ui;
};
#endif // UPDATER_H
