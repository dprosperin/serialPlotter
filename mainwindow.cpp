#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSerialPortInfo>
#include <QSerialPort>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Disable window resizing
    setFixedSize(size());

    refreshDeviceList();
    Debug::printSerialPorts();

    initSerialPort();

    connect(ui->refreshDeviceListButton, &QPushButton::clicked, this, [=]() {
        qDebug() << "refreshDeviceListButton clicked\n";
        Debug::printSerialPorts();
        MainWindow::refreshDeviceList();
    });

    connect(ui->connectionButton, &QPushButton::clicked, this, [=]() {
        qDebug() << "Try serial connection\n";

        QComboBox* deviceSelectionList = ui->deviceSelectionList;
        unsigned int currentBaudrate = deviceSelectionList->currentText().toInt();

        serialPort->setBaudRate(currentBaudrate);
        if (serialPort->open(QIODeviceBase::ReadWrite))
            qDebug() << "Serial port successfully opened\n";
        else
            qDebug() << "Failure to open the serial port\n";
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::refreshDeviceList()
{
    qDebug() << "Refresh device list\n";

    QComboBox* deviceSelectionList = ui->deviceSelectionList;

    deviceSelectionList->clear();

    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos)
    {
        if (portInfo.manufacturer() == QString("Arduino"))
        {
            deviceSelectionList->addItem(portInfo.systemLocation() + " : " + portInfo.description());
        }
    }

    deviceSelectionList->setCurrentIndex(0);
}

void MainWindow::initSerialPort()
{
    serialPort = new QSerialPort();

    /*
     * Configure the serial port as follows :
     *  - no parity
     *  - 8 bits for data
     *  - no flow control
     *  - 1 stop bit
     */
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setFlowControl(QSerialPort::NoFlowControl);
    serialPort->setStopBits(QSerialPort::OneStop);
}

void Debug::printSerialPorts()
{
    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos) {
        qDebug() << "\n"
                 << "Port:" << portInfo.portName() << "\n"
                 << "Location:" << portInfo.systemLocation() << "\n"
                 << "Description:" << portInfo.description() << "\n"
                 << "Manufacturer:" << portInfo.manufacturer() << "\n"
                 << "Serial number:" << portInfo.serialNumber() << "\n"
                 << "Vendor Identifier:"
                 << (portInfo.hasVendorIdentifier()
                         ? QByteArray::number(portInfo.vendorIdentifier(), 16)
                         : QByteArray()) << "\n"
                 << "Product Identifier:"
                 << (portInfo.hasProductIdentifier()
                         ? QByteArray::number(portInfo.productIdentifier(), 16)
                         : QByteArray());
    }
}
