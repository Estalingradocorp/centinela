#include "Comms/EnlaceSerial.h"

#include <QSerialPortInfo>

EnlaceSerial::EnlaceSerial(GestorEnlaces *gestor,
                           const QString &nombrePuerto,
                           qint32 velocidad,
                           QObject *parent)
    : EnlaceInterfaz(gestor, parent)
    , _nombrePuerto(nombrePuerto)
    , _velocidad(velocidad)
{
    _puertoSerie = new QSerialPort(this);
    _puertoSerie->setPortName(_nombrePuerto);
    _puertoSerie->setBaudRate(_velocidad);
    _puertoSerie->setDataBits(QSerialPort::Data8);
    _puertoSerie->setParity(QSerialPort::NoParity);
    _puertoSerie->setStopBits(QSerialPort::OneStop);
    _puertoSerie->setFlowControl(QSerialPort::NoFlowControl);

    QObject::connect(_puertoSerie, &QSerialPort::readyRead, this, &EnlaceSerial::_recibirDatos);
    QObject::connect(_puertoSerie, &QSerialPort::errorOccurred, this,
                     [this](QSerialPort::SerialPortError error) {
        if (error != QSerialPort::NoError) {
            emit errorOcurrido(QStringLiteral("Error de puerto serie: %1")
                                   .arg(_puertoSerie->errorString()));
        }
    });
}

QString EnlaceSerial::nombre() const
{
    return QStringLiteral("Serial %1 @ %2").arg(_nombrePuerto).arg(_velocidad);
}

bool EnlaceSerial::estaConectado() const
{
    return _puertoSerie->isOpen();
}

bool EnlaceSerial::conectar()
{
    if (estaConectado()) {
        return true;
    }
    _puertoSerie->setPortName(_nombrePuerto);
    if (_puertoSerie->open(QIODevice::ReadWrite)) {
        emit conectado();
        return true;
    }
    emit errorOcurrido(QStringLiteral("No se pudo abrir el puerto %1: %2")
                           .arg(_nombrePuerto, _puertoSerie->errorString()));
    return false;
}

void EnlaceSerial::desconectar()
{
    if (estaConectado()) {
        _puertoSerie->close();
        emit desconectado();
    }
}

qint64 EnlaceSerial::escribir(const QByteArray &datos)
{
    if (!estaConectado()) {
        return -1;
    }
    const qint64 enviados = _puertoSerie->write(datos);
    if (enviados > 0) {
        marcarEnvio(enviados);
        emit bytesEnviados(datos);
    }
    return enviados;
}

void EnlaceSerial::_recibirDatos()
{
    const QByteArray datos = _puertoSerie->readAll();
    if (!datos.isEmpty()) {
        marcarRecepcion(datos.size());
        emit bytesRecibidos(datos);
    }
}

QStringList EnlaceSerial::puertosDisponibles()
{
    QStringList lista;
    const QList<QSerialPortInfo> puertos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : puertos) {
        lista.append(info.portName());
    }
    return lista;
}
