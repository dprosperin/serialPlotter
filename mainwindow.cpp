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

    setMsgStatus("Liaison série fermé");

    if (!std::empty(availableDevices))
    {
        currentDevice = availableDevices.at(ui->deviceSelectionList->currentIndex());
        qDebug() << "Current device : " << currentDevice.portName() << "\n";
    }

    connect(ui->refreshDeviceListButton, &QPushButton::clicked, this, [=]() {
        Debug::printSerialPorts();
        MainWindow::refreshDeviceList();
    });

    connect(ui->connectionButton, &QPushButton::clicked, this, [=]() {


        QComboBox* speedSelectionList = ui->speedSelectionList;
        currentBaudrate = speedSelectionList->currentText().toInt();

        if (serialPort->isOpen())
        {
            closeSerialPort();

        } else if (!currentDevice.isNull())
        {
            qDebug() << "Try serial connection";
            qDebug() << "=====================\n";

            qDebug() << "Speed:  " << currentBaudrate;
            qDebug() << "Device: " << currentDevice.portName();

            serialPort->setPort(currentDevice);
            serialPort->setBaudRate(currentBaudrate);
            if (serialPort->open(QIODeviceBase::ReadWrite))
            {
                qDebug() << "Serial port successfully opened\n";
                ui->connectionButton->setText("Fermer");
                setMsgStatus("Liaison série ouverte");
                ui->sendButton->setEnabled(true);
            }
            else
                qCritical() << "Failure to open the serial port\n";
        } else
        {
            qDebug() << "The selected device is not available\n";
            setMsgStatus(serialPort->portName() + "n'est pas disponible");
        }
    });

    connect(ui->deviceSelectionList, &QComboBox::activated, this, [=](int index) {
        currentDevice = availableDevices.at(index);
        qDebug() << "Current device : " << currentDevice.portName() << "\n";
    });

    connect(ui->sendButton, &QPushButton::clicked, this, [=]() {
        if (serialPort->isOpen()
            && !ui->textField->text().isEmpty())
        {
            sendString(ui->textField->text());
            ui->textField->clear();
        }
    });

    connect(ui->textField, &QLineEdit::returnPressed, this, [=]() {
        if (serialPort->isOpen()
            && !ui->textField->text().isEmpty())
        {
            sendString(ui->textField->text());
            ui->textField->clear();
        }
    });

    connect(serialPort, &QSerialPort::readyRead, this, [=]() {
        QByteArray data = serialPort->readAll();
        qDebug() << "Received:" << data;

        QString message = QString::fromUtf8(data);
        qDebug() << "Text:" << message;

        receivedString(message);
    });

    connect(serialPort, &QSerialPort::errorOccurred, this,
            [&](QSerialPort::SerialPortError error) {

        if (error == QSerialPort::NoError)
            return;

        qWarning() << "Serial error detected:" << serialPort->errorString();

        switch (error) {
        /*
         * TODO: Handle others errors
         */
        case QSerialPort::DeviceNotFoundError:
            qCritical() << "Device " << serialPort->portName() << " does not exit";
            break;

        case QSerialPort::PermissionError:
            qCritical() << "Unable to open serial port:"
                        << serialPort->portName()
                        << "- Port already in use or insufficient access rights";
            break;

        case QSerialPort::OpenError:
            qCritical() << "Serial port: " << serialPort->portName()
                        << "is already open in this object instance";
            break;

        case QSerialPort::NotOpenError:
            qCritical() << "Serial port: " << serialPort->portName() << "\n"
                        << "Serial operation failed: attempted to perform an action that requires the device to be open";
            break;

        case QSerialPort::ResourceError:
            qCritical() << "The device" << serialPort->portName()
                        << "has become unavailable or was unexpectedly removed.";

            closeSerialPort();
            break;

        case QSerialPort::UnknownError:
            qCritical() << "An unknown error is not handled";
            qCritical() << "Leaving ;)";
            exit(-1);
            break;

        default:
            qCritical() << "An unknown error is not handled: " << error;
            qCritical() << "Leaving ;)";
            exit(-1);
            break;
        }
    });
}

MainWindow::~MainWindow()
{
    if (serialPort->isOpen())
    {
        closeSerialPort();
    }

    delete ui;
}

void MainWindow::refreshDeviceList()
{
    qDebug() << "Refresh device list";

    QComboBox* deviceSelectionList = ui->deviceSelectionList;

    deviceSelectionList->clear();
    availableDevices.clear();

    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos)
    {
        if (portInfo.manufacturer() == QString("Arduino"))
        {
            deviceSelectionList->addItem(portInfo.systemLocation() + " : " + portInfo.description());
            availableDevices.push_back(portInfo);
        }
    }

    if (std::empty(availableDevices))
    {
        qDebug() << "No Arduino board detected";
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

void MainWindow::setMsgStatus(const QString &msg)
{
    ui->connectionStatus->setText("Status : " + msg);
}

void MainWindow::closeSerialPort()
{
    qDebug() << "The connexion is closed";
    serialPort->close();
    setMsgStatus("Liaison série fermé");
    ui->connectionButton->setText("Ouvrir");
    ui->sendButton->setEnabled(false);
}

void MainWindow::receivedString(const QString &text)
{
    if (serialPort->isOpen())
    {
        ui->consolePlainText->appendPlainText("-> " + text);
    }
}

void MainWindow::sendString(const QString &text)
{
    if (serialPort->isOpen())
    {
        ui->consolePlainText->appendPlainText("<- " + text);
        serialPort->write(text.toUtf8());
        serialPort->flush();
    }
}

void Debug::printSerialPorts()
{
    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos) {
        if (portInfo.manufacturer() == QString("Arduino"))
        {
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
}
