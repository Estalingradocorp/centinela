// ============================================================================
//  PluginGenerico: plugin de reserva para autopilotos genéricos.
//  Soporta el conjunto mínimo de modos comunes a cualquier firmware.
// ============================================================================

#ifndef PLUGINGENERICO_H
#define PLUGINGENERICO_H

#include "FirmwarePlugin/PluginFirmware.h"

class PluginGenerico : public PluginFirmware
{
    Q_OBJECT

public:
    explicit PluginGenerico(QObject *parent = nullptr);

    QString nombre() const override;
    QStringList modosVuelo() const override;
    QString traducirModo(quint32 modoPersonalizado) const override;
};

#endif // PLUGINGENERICO_H
