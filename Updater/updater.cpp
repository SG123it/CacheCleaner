#include "updater.h"
#include "ui_updater.h"

updater::updater(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::updater)
{
    ui->setupUi(this);
}

updater::~updater()
{
    delete ui;
}
