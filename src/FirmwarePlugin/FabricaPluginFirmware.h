// ============================================================================
//  FabricaPluginFirmware: fábrica de plugins de firmware.
//  Decide qué plugin corresponde a cada vehículo según el autopiloto
//  anunciado en su latido MAVLink.
// ============================================================================

#ifndef FABRICAPLUGINFIRMWARE_H
#define FABRICAPLUGINFIRMWARE_H

#include <QObject>

#include "Comms/ProtocoloMAVLink.h"

class PluginFirmware;
class GestorMultiVehiculo;

class FabricaPluginFirmware : public QObject
{
    Q_OBJECT

public:
    explicit FabricaPluginFirmware(QObject *parent = nullptr);

    /// Crea el plugin adecuado para el vehículo cuyo latido se indica.
    PluginFirmware *crearPlugin(const MensajeMAVLink &latido) const;

    /// Plugin genérico de reserva (cualquier autopiloto desconocido).
    PluginFirmware *crearPluginGenerico() const;

    /// Asocia los plugins a los vehículos administrados.
    void establecerGestorVehiculos(GestorMultiVehiculo *gestor);

private:
    GestorMultiVehiculo *_gestor = nullptr;
};

#endif // FABRICAPLUGINFIRMWARE_H
