#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSerialPort>
#include <QSerialPortInfo>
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
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void refreshDeviceList();
    void initSerialPort();
    void setMsgStatus(const QString &msg);
    void closeSerialPort();
    void sendString(const QString &string);
    void receivedString(const QString &text);

private:
    Ui::MainWindow                  *ui;
    QSerialPort                     *serialPort;
    QSerialPortInfo                 currentDevice;
    unsigned int                    currentBaudrate;
    std::vector<QSerialPortInfo>    availableDevices;
};

namespace Debug
{
    void printSerialPorts();
}
#endif // MAINWINDOW_H
