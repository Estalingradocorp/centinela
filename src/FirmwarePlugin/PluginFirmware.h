// ============================================================================
//  PluginFirmware: abstracción de diferencias entre autopilotos.
//
//  Patrón Estrategia: cada firmware (PX4, ArduPilot, genérico) se modela como
//  una subclase que personaliza modos de vuelo, parámetros y comportamientos.
//  El resto de la aplicación no conoce detalles específicos de cada firmware.
// ============================================================================

#ifndef PLUGINFIRMWARE_H
#define PLUGINFIRMWARE_H

#include <QObject>
#include <QStringList>

class Vehiculo;
struct MensajeMAVLink;

class PluginFirmware : public QObject
{
    Q_OBJECT

public:
    explicit PluginFirmware(QObject *parent = nullptr);

    /// Nombre del firmware (para la interfaz de configuración).
    virtual QString nombre() const = 0;

    /// Modos de vuelo soportados por este firmware.
    virtual QStringList modosVuelo() const = 0;

    /// Traduce un id de modo personalizado a texto legible.
    virtual QString traducirModo(quint32 modoPersonalizado) const = 0;

    /// Indica si el vehículo soporta planos de vuelo con este firmware.
    virtual bool soportaMisiones() const { return true; }

    /// Indica si el firmware admite el comando indicado.
    virtual bool soportaComando(quint16 comando) const { return true; }

    /// Vehículo asociado a este plugin.
    Vehiculo *vehiculo() const { return _vehiculo; }
    void establecerVehiculo(Vehiculo *vehiculo) { _vehiculo = vehiculo; }

    /// Permite que el plugin observe los mensajes del vehículo.
    virtual void procesarMensaje(const MensajeMAVLink &mensaje);

protected:
    Vehiculo *_vehiculo = nullptr;
};

#endif // PLUGINFIRMWARE_H
