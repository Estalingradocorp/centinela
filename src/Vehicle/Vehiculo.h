// ============================================================================
//  Vehiculo: representación lógica de un vehículo conectado.
//
//  Abstrae todo el estado de un vehículo (posición, actitud, batería, modo de
//  vuelo, enlaces) y lo expone a la interfaz mediante propiedades. Cada
//  vehículo posee su gestor de parámetros y su gestor de misión.
// ============================================================================

#ifndef VEHICULO_H
#define VEHICULO_H

#include <QObject>
#include <QGeoCoordinate>

#include "Comms/ProtocoloMAVLink.h"
#include "FactSystem/GestorParametros.h"
#include "FirmwarePlugin/PluginFirmware.h"
#include "MissionManager/GestorMision.h"

class GestorMultiVehiculo;
class QTimer;

class Vehiculo : public QObject
{
    Q_OBJECT

    // --- Identidad ------------------------------------------------------
    Q_PROPERTY(int idSistema READ idSistema CONSTANT)
    Q_PROPERTY(int idComponente READ idComponente CONSTANT)
    Q_PROPERTY(QString tipoVehiculoTexto READ tipoVehiculoTexto CONSTANT)
    Q_PROPERTY(QString nombre READ nombre CONSTANT)

    // --- Telemetría -----------------------------------------------------
    Q_PROPERTY(QGeoCoordinate posicion READ posicion NOTIFY posicionCambiada)
    Q_PROPERTY(double altitudRelativa READ altitudRelativa NOTIFY telemetriaActualizada)
    Q_PROPERTY(double rumbo READ rumbo NOTIFY telemetriaActualizada)
    Q_PROPERTY(double cabeceo READ cabeceo NOTIFY telemetriaActualizada)
    Q_PROPERTY(double alabeo READ alabeo NOTIFY telemetriaActualizada)
    Q_PROPERTY(double velocidadAire READ velocidadAire NOTIFY telemetriaActualizada)
    Q_PROPERTY(double velocidadTierra READ velocidadTierra NOTIFY telemetriaActualizada)

    // --- Energía --------------------------------------------------------
    Q_PROPERTY(double voltajeBateria READ voltajeBateria NOTIFY telemetriaActualizada)
    Q_PROPERTY(double corrienteBateria READ corrienteBateria NOTIFY telemetriaActualizada)
    Q_PROPERTY(int nivelBateria READ nivelBateria NOTIFY telemetriaActualizada)

    // --- Estado de operación -------------------------------------------
    Q_PROPERTY(bool latidoVivo READ latidoVivo NOTIFY latidoCambiado)
    Q_PROPERTY(bool enVuelo READ enVuelo NOTIFY estadoVueloCambiado)
    Q_PROPERTY(QString modoVuelo READ modoVuelo NOTIFY modoVueloCambiado)

    // --- Servicios expuestos a la interfaz -----------------------------
    Q_PROPERTY(GestorMision *gestorMision READ gestorMision CONSTANT)
    Q_PROPERTY(GestorParametros *gestorParametros READ gestorParametros CONSTANT)
    Q_PROPERTY(PluginFirmware *pluginFirmware READ pluginFirmware CONSTANT)

public:
    explicit Vehiculo(quint8 idSistema,
                      quint8 idComponente,
                      GestorMultiVehiculo *gestor,
                      QObject *parent = nullptr);

    // --- Identidad ------------------------------------------------------
    quint8 idSistema() const { return _idSistema; }
    quint8 idComponente() const { return _idComponente; }
    QString tipoVehiculoTexto() const;
    QString nombre() const { return QStringLiteral("Vehículo %1").arg(_idSistema); }

    // --- Telemetría ------------------------------------------------------
    QGeoCoordinate posicion() const { return _posicion; }
    double altitudRelativa() const { return _altitudRelativa; }
    double rumbo() const { return _rumbo; }
    double cabeceo() const { return _cabeceo; }
    double alabeo() const { return _alabeo; }
    double velocidadAire() const { return _velocidadAire; }
    double velocidadTierra() const { return _velocidadTierra; }

    // --- Energía ----------------------------------------------------------
    double voltajeBateria() const { return _voltajeBateria; }
    double corrienteBateria() const { return _corrienteBateria; }
    int nivelBateria() const { return _nivelBateria; }

    // --- Estado -----------------------------------------------------------
    bool latidoVivo() const { return _latidoVivo; }
    bool enVuelo() const { return _enVuelo; }
    QString modoVuelo() const { return _modoVuelo; }

    // --- Servicios ---------------------------------------------------------
    GestorParametros *gestorParametros() const { return _gestorParametros; }
    GestorMision      *gestorMision() const { return _gestorMision; }
    PluginFirmware    *pluginFirmware() const { return _pluginFirmware; }
    void establecerPluginFirmware(PluginFirmware *plugin) { _pluginFirmware = plugin; }

    /// Procesa un mensaje MAVLink destinado a este vehículo.
    void procesarMensaje(const MensajeMAVLink &mensaje);

    /// Envía un comando de armado/desarmado.
    Q_INVOKABLE void armar(bool armar);
    Q_INVOKABLE void despegar(double altitud);
    Q_INVOKABLE void aterrizar();
    Q_INVOKABLE void cambiarModo(const QString &modo);

    Q_SIGNAL void posicionCambiada();
    Q_SIGNAL void telemetriaActualizada();
    Q_SIGNAL void latidoCambiado();
    Q_SIGNAL void estadoVueloCambiado();
    Q_SIGNAL void modoVueloCambiado();

private:
    void _procesarLatido(const MensajeMAVLink &mensaje);
    void _procesarPosicion(const MensajeMAVLink &mensaje);
    void _procesarActitud(const MensajeMAVLink &mensaje);
    void _procesarEstado(const MensajeMAVLink &mensaje);

    GestorMultiVehiculo *_gestor = nullptr;
    GestorParametros    *_gestorParametros = nullptr;
    GestorMision        *_gestorMision = nullptr;
    PluginFirmware      *_pluginFirmware = nullptr;

    quint8  _idSistema = 0;
    quint8  _idComponente = 0;
    quint8  _tipo = 0;

    QGeoCoordinate _posicion;
    double _altitudRelativa = 0.0;
    double _rumbo = 0.0;
    double _cabeceo = 0.0;
    double _alabeo = 0.0;
    double _velocidadAire = 0.0;
    double _velocidadTierra = 0.0;
    double _voltajeBateria = 0.0;
    double _corrienteBateria = 0.0;
    int    _nivelBateria = 0;

    bool   _latidoVivo = false;
    bool   _enVuelo = false;
    QString _modoVuelo = QStringLiteral("Desconocido");
    QTimer *_temporizadorLatido = nullptr;
};

#endif // VEHICULO_H
