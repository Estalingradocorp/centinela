#include "Comms/EnlaceSimulado.h"

#include <QtMath>

#include "Comms/FabricaTramasMAVLink.h"

EnlaceSimulado::EnlaceSimulado(GestorEnlaces *gestor,
                               quint8 idSistema,
                               QObject *parent)
    : EnlaceInterfaz(gestor, parent)
    , _idSistema(idSistema)
{
    _temporizador = new QTimer(this);
    _temporizador->setInterval(200); // 5 Hz de telemetría simulada
    QObject::connect(_temporizador, &QTimer::timeout, this, &EnlaceSimulado::_generarTelemetria);
}

QString EnlaceSimulado::nombre() const
{
    return QStringLiteral("Simulador (sistema %1)").arg(_idSistema);
}

bool EnlaceSimulado::conectar()
{
    if (_conectado) {
        return true;
    }
    _conectado = true;
    _temporizador->start();
    emit conectado();
    return true;
}

void EnlaceSimulado::desconectar()
{
    if (!_conectado) {
        return;
    }
    _conectado = false;
    _enVuelo = false;
    _temporizador->stop();
    emit desconectado();
    emit estadoVueloCambiado();
}

qint64 EnlaceSimulado::escribir(const QByteArray &datos)
{
    marcarEnvio(datos.size());
    emit bytesEnviados(datos);
    return datos.size();
}

void EnlaceSimulado::establecerOrigen(double latitud, double longitud, double altitudMetros)
{
    _latitud = latitud;
    _longitud = longitud;
    _altitud = altitudMetros;
}

void EnlaceSimulado::iniciarVuelo()
{
    _enVuelo = true;
    _altitudObjetivo = qMax(50.0, _altitud + 100.0);
    _velocidad = 8.0;
    _radio = 0.0009; // radio de giro aproximado en grados
    emit estadoVueloCambiado();
}

void EnlaceSimulado::detenerVuelo()
{
    _enVuelo = false;
    _velocidad = 0.0;
    emit estadoVueloCambiado();
}

void EnlaceSimulado::_actualizarPosicion()
{
    if (!_enVuelo) {
        // Ascenso/descenso suave según objetivo.
        const double delta = (_altitudObjetivo - _altitud) * 0.05;
        _altitud += qBound(-2.0, delta, 2.0);
        return;
    }

    _rumbo += 3.0;
    if (_rumbo >= 360.0) {
        _rumbo -= 360.0;
    }

    const double rad = qDegreesToRadians(_rumbo);
    _longitud += qCos(rad) * _radio;
    _latitud += qSin(rad) * _radio * 0.85;

    if (_altitud < _altitudObjetivo) {
        _altitud = qMin(_altitudObjetivo, _altitud + 0.8);
    }
}

void EnlaceSimulado::_generarTelemetria()
{
    _actualizarPosicion();
    ++_secuencia;

    // Latido (cada ciclo).
    QByteArray latido = FabricaTramasMAVLink::corazon(_idSistema, _idComponente,
                                                      2 /*cuadricóptero*/, 0,
                                                      _enVuelo ? 4 : 0);
    emit bytesRecibidos(latido);

    // Posición global.
    const quint16 rumbo = static_cast<quint16>(qRound(_rumbo));
    QByteArray posicion = FabricaTramasMAVLink::posicionGlobalInt(
        _idSistema, _idComponente,
        static_cast<qint32>(_latitud * 1e7),
        static_cast<qint32>(_longitud * 1e7),
        static_cast<qint32>(_altitud * 1000.0),
        rumbo);
    emit bytesRecibidos(posicion);

    // Actitud simulada con pequeñas oscilaciones.
    const float cabeceo = _enVuelo ? 0.02f : 0.0f;
    const float alabeo  = _enVuelo ? 0.05f : 0.0f;
    QByteArray actitud = FabricaTramasMAVLink::actitud(_idSistema, _idComponente,
                                                       cabeceo, alabeo,
                                                       static_cast<float>(qDegreesToRadians(_rumbo)));
    emit bytesRecibidos(actitud);

    // Estado del sistema y batería (desgaste simulado).
    const quint8 nivel = static_cast<quint8>(qMax(0, 100 - static_cast<int>(_secuencia / 200)));
    QByteArray estado = FabricaTramasMAVLink::estadoSistema(
        _idSistema, _idComponente, 14900, 2200, nivel);
    emit bytesRecibidos(estado);

    QByteArray bateria = FabricaTramasMAVLink::estadoBateria(
        _idSistema, _idComponente, 14.9f, 22.0f, static_cast<qint8>(nivel));
    emit bytesRecibidos(bateria);

    // Mensaje de estado de texto (esporádico).
    if (_secuencia % 125 == 0) {
        QByteArray texto = FabricaTramasMAVLink::cambioEstado(
            _idSistema, _idComponente, 6,
            _enVuelo ? QStringLiteral("Vuelo simulado en curso")
                     : QStringLiteral("Vehículo en tierra"));
        emit bytesRecibidos(texto);
    }
}
