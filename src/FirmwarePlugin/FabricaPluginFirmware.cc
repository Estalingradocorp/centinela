#include "FirmwarePlugin/FabricaPluginFirmware.h"

#include "FirmwarePlugin/PluginFirmware.h"
#include "FirmwarePlugin/PluginGenerico.h"
#include "Vehicle/GestorMultiVehiculo.h"
#include "Vehicle/Vehiculo.h"

FabricaPluginFirmware::FabricaPluginFirmware(QObject *parent)
    : QObject(parent)
{
}

PluginFirmware *FabricaPluginFirmware::crearPlugin(const MensajeMAVLink &latido) const
{
    // El tipo de autopiloto se encuentra en el byte 1 de la carga del latido.
    // 3 = ArduPilot, 12 = PX4, 8 = ArduPilotMega (legado).
    const quint8 autopiloto = ProtocoloMAVLink::leerByte(latido.carga, 1);

    PluginFirmware *plugin = nullptr;
    switch (autopiloto) {
    case 3:
    case 8:
        // ArduPilot: se crearía PluginArduPilot. Por ahora genérico.
        plugin = crearPluginGenerico();
        break;
    case 12:
        // PX4: se crearía PluginPX4.
        plugin = crearPluginGenerico();
        break;
    default:
        plugin = crearPluginGenerico();
        break;
    }

    return plugin;
}

PluginFirmware *FabricaPluginFirmware::crearPluginGenerico() const
{
    return new PluginGenerico;
}

void FabricaPluginFirmware::establecerGestorVehiculos(GestorMultiVehiculo *gestor)
{
    _gestor = gestor;
}
