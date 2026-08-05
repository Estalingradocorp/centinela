#include "FirmwarePlugin/PluginFirmware.h"

#include "Vehicle/Vehiculo.h"

PluginFirmware::PluginFirmware(QObject *parent)
    : QObject(parent)
{
}

void PluginFirmware::procesarMensaje(const MensajeMAVLink &mensaje)
{
    Q_UNUSED(mensaje);
}
