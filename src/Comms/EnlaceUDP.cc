#include "Comms/EnlaceUDP.h"

EnlaceUDP::EnlaceUDP(GestorEnlaces *gestor,
                     const QString &direccionRemota,
                     quint16 puertoLocal,
                     quint16 puertoRemoto,
                     QObject *parent)
    : EnlaceInterfaz(gestor, parent)
    , _direccionRemota(direccionRemota)
    , _puertoLocal(puertoLocal)
    , _puertoRemoto(puertoRemoto)
{
    _socket = new QUdpSocket(this);
}

QString EnlaceUDP::nombre() const
{
    return QStringLiteral("UDP %1:%2").arg(_direccionRemota).arg(_puertoLocal);
}

bool EnlaceUDP::estaConectado() const
{
    return _conectado && _socket->state() == QAbstractSocket::BoundState;
}

bool EnlaceUDP::conectar()
{
    if (_conectado) {
        return true;
    }
    if (_socket->bind(QHostAddress::Any, _puertoLocal,
                      QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)) {
        QObject::connect(_socket, &QUdpSocket::readyRead, this, &EnlaceUDP::_recibirDatos);
        _conectado = true;
        emit conectado();
        return true;
    }
    emit errorOcurrido(QStringLiteral("No fue posible abrir el puerto UDP %1").arg(_puertoLocal));
    return false;
}

void EnlaceUDP::desconectar()
{
    if (!_conectado) {
        return;
    }
    _socket->disconnect(this);
    _socket->close();
    _conectado = false;
    emit desconectado();
}

qint64 EnlaceUDP::escribir(const QByteArray &datos)
{
    if (!_conectado) {
        return -1;
    }
    const qint64 enviados = _socket->writeDatagram(datos, QHostAddress(_direccionRemota), _puertoRemoto);
    if (enviados > 0) {
        marcarEnvio(enviados);
        emit bytesEnviados(datos);
    }
    return enviados;
}

void EnlaceUDP::_recibirDatos()
{
    while (_socket->hasPendingDatagrams()) {
        QByteArray datos;
        datos.resize(static_cast<int>(_socket->pendingDatagramSize()));
        _socket->readDatagram(datos.data(), datos.size());
        marcarRecepcion(datos.size());
        emit bytesRecibidos(datos);
    }
}
