#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Disable window resizing
    setFixedSize(size());
}

MainWindow::~MainWindow()
{
    delete ui;
}
