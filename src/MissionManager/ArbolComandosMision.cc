#include "MissionManager/ArbolComandosMision.h"

ArbolComandosMision::ArbolComandosMision(QObject *parent)
    : QObject(parent)
{
    _comandos = {
        { 16,  QStringLiteral("Despegue"),
          QStringLiteral("Comando el despegue automático del vehículo hasta la altitud indicada."),
          true, { QStringLiteral("Altitud (m)") } },
        { 20,  QStringLiteral("Waypoint"),
          QStringLiteral("Punto de paso con altitud y velocidad de crucero."),
          true, { QStringLiteral("Velocidad (m/s)") } },
        { 21,  QStringLiteral("Waypoint en tierra"),
          QStringLiteral("Punto de navegación a nivel del suelo."),
          true, { QStringLiteral("Radio de aceptación (m)") } },
        { 22,  QStringLiteral("Loiter ilimitado"),
          QStringLiteral("Mantiene al vehículo orbitando en un punto de forma indefinida."),
          true, { QStringLiteral("Altitud (m)") } },
        { 85,  QStringLiteral("Aterrizaje"),
          QStringLiteral("Inicia el aterrizaje automático en el punto indicado."),
          true, {} },
        { 95,  QStringLiteral("Retorno al punto de inicio (RTL)"),
          QStringLiteral("Regresa al vehículo al punto de inicio del plan."),
          false, {} },
        { 178, QStringLiteral("Cambio de altitud"),
          QStringLiteral("Ajusta la altitud del vehículo en el punto indicado."),
          true, { QStringLiteral("Nueva altitud (m)") } },
        { 179, QStringLiteral("Cambio de velocidad"),
          QStringLiteral("Ajusta la velocidad de crucero para los siguientes puntos."),
          false, { QStringLiteral("Velocidad (m/s)") } },
        { 183, QStringLiteral("Captura de imagen"),
          QStringLiteral("Dispara la cámara aérea en el punto indicado."),
          true, {} },
        { 5100, QStringLiteral("Relevamiento de área"),
          QStringLiteral("Genera pasadas paralelas sobre un área poligonal."),
          false, {} },
        { 5101, QStringLiteral("Patrón de aterrizaje"),
          QStringLiteral("Aproximación en línea recta hasta el punto de aterrizaje."),
          false, {} },
    };
}

const InformacionComando *ArbolComandosMision::informacion(quint16 comando) const
{
    for (const InformacionComando &info : _comandos) {
        if (info.comando == comando) {
            return &info;
        }
    }
    return nullptr;
}

QString ArbolComandosMision::nombreComando(int comando) const
{
    const InformacionComando *info = informacion(static_cast<quint16>(comando));
    return info ? info->nombre : QStringLiteral("Comando %1").arg(comando);
}

QStringList ArbolComandosMision::nombresComandos() const
{
    QStringList nombres;
    for (const InformacionComando &info : _comandos) {
        nombres.append(info.nombre);
    }
    return nombres;
}
