#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSerialPort>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void refreshDeviceList();
    void initSerialPort();

private:
    Ui::MainWindow *ui;
    QSerialPort *serialPort;
};

namespace Debug
{
    void printSerialPorts();
}
#endif // MAINWINDOW_H
