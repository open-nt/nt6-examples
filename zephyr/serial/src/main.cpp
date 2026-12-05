// MIT License - see LICENSE
/*!
    \page zephyr-serial.html
    \title Zephyr: Serial Port
    \brief Nt SerialPort on Zephyr.

    Nt SerialPort on Zephyr: lists the UARTs of the board, opens one (lpuart2 on the MIMXRT1170-EVKB, which the
    overlay puts in loopback mode) and writes a line every second, which comes back through the UART and is printed.
    On a board without lpuart2, change the name to another port that availablePorts() lists; not the one of the
    console.

    \section1 Building and running

    A Zephyr application, built with west against a checkout of Nt; see \l{Zephyr examples}:

    \badcode
    west build -b mimxrt1170_evk/mimxrt1176/cm7 zephyr/serial -- -DNT_ROOT=$PWD/../Nt6
    \endcode

    \section1 Classes used

    QByteArray, QCoreApplication, QDebug, QIODevice, QObject, QSerialPort, QSerialPortInfo, QTimer.

    Source: \l{https://github.com/open-nt/nt6-examples/blob/main/zephyr/serial/src/main.cpp}{zephyr/serial/src/main.cpp}
*/
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QTimer>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>

int main() {
  int argc = 1;
  char name[] = "serial";
  char *argv[] = {name, nullptr};
  QCoreApplication app(argc, argv);

  for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
    qInfo() << "port" << info.portName() << info.systemLocation();

  QSerialPort port;
  port.setPortName(QStringLiteral("lpuart2"));
  port.setBaudRate(QSerialPort::Baud115200);
  QObject::connect(&port, &QSerialPort::readyRead, [&port] {
    while (port.canReadLine())
      qInfo() << "received" << port.readLine().trimmed();
  });
  QObject::connect(&port, &QSerialPort::errorOccurred,
                   [&port](QSerialPort::SerialPortError error) {
                     if (error != QSerialPort::NoError)
                       qWarning() << "error:" << port.errorString();
                   });
  if (!port.open(QIODevice::ReadWrite)) {
    qWarning() << "cannot open" << port.portName() << port.errorString();
    return 1;
  }
  qInfo() << "opened" << port.portName() << "at" << port.baudRate() << "baud";

  int counter = 0;
  QTimer timer;
  QObject::connect(&timer, &QTimer::timeout, [&] {
    const QByteArray line = "line " + QByteArray::number(counter++) + "\n";
    port.write(line);
    qInfo() << "sent    " << line.trimmed();
  });
  timer.start(1000);
  return app.exec();
}
