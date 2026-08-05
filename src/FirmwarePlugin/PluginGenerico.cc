#include "FirmwarePlugin/PluginGenerico.h"

PluginGenerico::PluginGenerico(QObject *parent)
    : PluginFirmware(parent)
{
}

QString PluginGenerico::nombre() const
{
    return QStringLiteral("Genérico");
}

QStringList PluginGenerico::modosVuelo() const
{
    return {
        QStringLiteral("Estabilizado"),
        QStringLiteral("Manual"),
        QStringLiteral("RTL"),
        QStringLiteral("Loiter"),
        QStringLiteral("Auto"),
        QStringLiteral("Despegar"),
        QStringLiteral("Aterrizar"),
    };
}

QString PluginGenerico::traducirModo(quint32 modoPersonalizado) const
{
    switch (modoPersonalizado) {
    case 0:  return QStringLiteral("Estabilizado");
    case 1:  return QStringLiteral("Manual");
    case 2:  return QStringLiteral("RTL");
    case 3:  return QStringLiteral("Loiter");
    case 4:  return QStringLiteral("Auto");
    case 5:  return QStringLiteral("Despegar");
    case 6:  return QStringLiteral("Aterrizar");
    default: return QStringLiteral("Modo %1").arg(modoPersonalizado);
    }
}
