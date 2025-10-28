#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSerialPortInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Disable window resizing
    setFixedSize(size());

    refreshDeviceList();
    Debug::printSerialPorts();

    connect(ui->refreshDeviceListButton, &QPushButton::clicked, this, [=]() {
        qDebug() << "refreshDeviceListButton clicked\n";
        Debug::printSerialPorts();
        MainWindow::refreshDeviceList();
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
