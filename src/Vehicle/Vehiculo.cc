#include "Vehicle/Vehiculo.h"

#include <QtMath>
#include <QTimer>

#include "Comms/FabricaTramasMAVLink.h"
#include "Comms/GestorEnlaces.h"
#include "FactSystem/GestorParametros.h"
#include "MissionManager/GestorMision.h"
#include "Vehicle/GestorMultiVehiculo.h"

Vehiculo::Vehiculo(quint8 idSistema,
                   quint8 idComponente,
                   GestorMultiVehiculo *gestor,
                   QObject *parent)
    : QObject(parent)
    , _gestor(gestor)
    , _idSistema(idSistema)
    , _idComponente(idComponente)
{
    _gestorParametros = new GestorParametros(this);
    _gestorMision = new GestorMision(this);

    // Vigilancia del latido: si no llegan mensajes durante 4 segundos, el
    // vehículo se considera desconectado. El temporizador se reinicia con
    // cada latido recibido.
    _temporizadorLatido = new QTimer(this);
    _temporizadorLatido->setInterval(4000);
    _temporizadorLatido->setSingleShot(true);
    QObject::connect(_temporizadorLatido, &QTimer::timeout, this, [this]() {
        if (_latidoVivo) {
            _latidoVivo = false;
            emit latidoCambiado();
        }
    });
    _temporizadorLatido->start();

    _posicion = QGeoCoordinate(20.677, -103.347);
}

QString Vehiculo::tipoVehiculoTexto() const
{
    switch (_tipo) {
    case 1:  return QStringLiteral("Avión");
    case 2:  return QStringLiteral("Cuadricóptero");
    case 3:  return QStringLiteral("Helicóptero");
    case 4:  return QStringLiteral("Barco");
    case 5:  return QStringLiteral("Vehículo terrestre");
    case 10: return QStringLiteral("Globo");
    default: return QStringLiteral("Vehículo");
    }
}

void Vehiculo::procesarMensaje(const MensajeMAVLink &mensaje)
{
    switch (mensaje.idMensaje) {
    case MensajeMAV::CORAZON:
        _procesarLatido(mensaje);
        break;
    case MensajeMAV::POSICION_GLOBAL_INT:
        _procesarPosicion(mensaje);
        break;
    case MensajeMAV::ACTITUD:
        _procesarActitud(mensaje);
        break;
    case MensajeMAV::SYS_STATUS:
    case MensajeMAV::ESTADO_BATERIA:
        _procesarEstado(mensaje);
        break;
    case MensajeMAV::PARAMETRO_VALOR: {
        const float valor = ProtocoloMAVLink::leerFlotante(mensaje.carga, 0);
        const quint8 tipo = ProtocoloMAVLink::leerByte(mensaje.carga, 4);
        const QByteArray idParametro = mensaje.carga.mid(5, 16).split('\0').first();
        _gestorParametros->actualizarParametro(QString::fromLatin1(idParametro), valor, tipo);
        break;
    }
    default:
        break;
    }
}

void Vehiculo::_procesarLatido(const MensajeMAVLink &mensaje)
{
    if (!_latidoVivo) {
        _latidoVivo = true;
        _tipo = ProtocoloMAVLink::leerByte(mensaje.carga, 0);
        emit latidoCambiado();
    }
    // Cada latido reinicia la cuenta para la vigilancia de desconexión.
    if (_temporizadorLatido) {
        _temporizadorLatido->start();
    }
}

void Vehiculo::_procesarPosicion(const MensajeMAVLink &mensaje)
{
    const qint32 lat = ProtocoloMAVLink::leerEnteroConSigno(mensaje.carga, 0);
    const qint32 lon = ProtocoloMAVLink::leerEnteroConSigno(mensaje.carga, 4);
    const qint32 altitudRelativa = ProtocoloMAVLink::leerEnteroConSigno(mensaje.carga, 12);
    const quint16 rumbo = ProtocoloMAVLink::leerCorto(mensaje.carga, 22);

    _posicion = QGeoCoordinate(lat / 1e7, lon / 1e7);
    _altitudRelativa = altitudRelativa / 1000.0;
    _rumbo = rumbo;

    emit posicionCambiada();
    emit telemetriaActualizada();
}

void Vehiculo::_procesarActitud(const MensajeMAVLink &mensaje)
{
    _cabeceo = qRadiansToDegrees(ProtocoloMAVLink::leerFlotante(mensaje.carga, 0));
    _alabeo  = qRadiansToDegrees(ProtocoloMAVLink::leerFlotante(mensaje.carga, 4));
    emit telemetriaActualizada();
}

void Vehiculo::_procesarEstado(const MensajeMAVLink &mensaje)
{
    if (mensaje.idMensaje == MensajeMAV::SYS_STATUS) {
        _voltajeBateria = ProtocoloMAVLink::leerCorto(mensaje.carga, 4) / 1000.0;
        _corrienteBateria = ProtocoloMAVLink::leerCorto(mensaje.carga, 6) / 100.0;
        _nivelBateria = ProtocoloMAVLink::leerByte(mensaje.carga, 24);
    } else { // ESTADO_BATERIA
        _voltajeBateria = ProtocoloMAVLink::leerFlotante(mensaje.carga, 32);
        _corrienteBateria = ProtocoloMAVLink::leerFlotante(mensaje.carga, 28);
        _nivelBateria = ProtocoloMAVLink::leerByte(mensaje.carga, 24);
    }
    emit telemetriaActualizada();
}

void Vehiculo::armar(bool armar)
{
    Q_UNUSED(armar);
    // En una integración real se enviaría COMMAND_LONG / MAV_CMD_COMPONENT_ARM_DISARM.
    // Centinela reserva aquí el punto de extensión.
    qInfo() << "Comando de armado recibido para" << nombre();
}

void Vehiculo::despegar(double altitud)
{
    Q_UNUSED(altitud);
    qInfo() << "Comando de despegue recibido para" << nombre();
}

void Vehiculo::aterrizar()
{
    qInfo() << "Comando de aterrizaje recibido para" << nombre();
}

void Vehiculo::cambiarModo(const QString &modo)
{
    _modoVuelo = modo;
    emit modoVueloCambiado();
}
