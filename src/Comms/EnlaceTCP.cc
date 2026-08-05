#include "Comms/EnlaceTCP.h"

EnlaceTCP::EnlaceTCP(GestorEnlaces *gestor,
                     const QString &servidor,
                     quint16 puerto,
                     QObject *parent)
    : EnlaceInterfaz(gestor, parent)
    , _servidor(servidor)
    , _puerto(puerto)
{
    _socket = new QTcpSocket(this);
    QObject::connect(_socket, &QTcpSocket::stateChanged, this, &EnlaceTCP::_estadoCambiado);
    QObject::connect(_socket, &QTcpSocket::readyRead, this, &EnlaceTCP::_recibirDatos);
    QObject::connect(_socket, &QTcpSocket::errorOccurred, this,
                     [this](QAbstractSocket::SocketError error) {
        if (error != QAbstractSocket::UnknownSocketError) {
            emit errorOcurrido(QStringLiteral("Error de conexión %1:%2: %3")
                                   .arg(_servidor).arg(_puerto).arg(_socket->errorString()));
        }
    });
}

QString EnlaceTCP::nombre() const
{
    return QStringLiteral("TCP %1:%2").arg(_servidor).arg(_puerto);
}

bool EnlaceTCP::estaConectado() const
{
    return _socket->state() == QAbstractSocket::ConnectedState;
}

bool EnlaceTCP::conectar()
{
    if (estaConectado()) {
        return true;
    }
    _socket->connectToHost(_servidor, _puerto);
    return _socket->waitForConnected(1500);
}

void EnlaceTCP::desconectar()
{
    if (estaConectado()) {
        _socket->disconnectFromHost();
    }
}

qint64 EnlaceTCP::escribir(const QByteArray &datos)
{
    if (!estaConectado()) {
        return -1;
    }
    const qint64 enviados = _socket->write(datos);
    if (enviados > 0) {
        marcarEnvio(enviados);
        emit bytesEnviados(datos);
    }
    return enviados;
}

void EnlaceTCP::_recibirDatos()
{
    const QByteArray datos = _socket->readAll();
    if (!datos.isEmpty()) {
        marcarRecepcion(datos.size());
        emit bytesRecibidos(datos);
    }
}

void EnlaceTCP::_estadoCambiado(QAbstractSocket::SocketState estado)
{
    switch (estado) {
    case QAbstractSocket::ConnectedState:
        emit conectado();
        break;
    case QAbstractSocket::UnconnectedState:
        emit desconectado();
        break;
    default:
        break;
    }
}
