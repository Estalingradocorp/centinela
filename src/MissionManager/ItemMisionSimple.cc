#include "MissionManager/ItemMisionSimple.h"

#include <QtMath>

#include "Comms/FabricaTramasMAVLink.h"

ItemMisionSimple::ItemMisionSimple(quint16 comando,
                                   const QGeoCoordinate &coordenada,
                                   double altitud,
                                   double velocidad,
                                   QObject *parent)
    : ItemMision(comando, parent)
    , _coordenada(coordenada)
    , _altitud(altitud)
    , _velocidad(velocidad)
{
}

QString ItemMisionSimple::descripcionComando() const
{
    switch (comando()) {
    case 16:  return QStringLiteral("Despegue");
    case 20:  return QStringLiteral("Waypoint");
    case 21:  return QStringLiteral("Waypoint en tierra");
    case 85:  return QStringLiteral("Aterrizaje");
    case 95:  return QStringLiteral("Ruta de regreso (RTL)");
    case 178: return QStringLiteral("Cambio de altitud");
    case 179: return QStringLiteral("Cambio de velocidad");
    default:  return QStringLiteral("Comando %1").arg(comando());
    }
}

void ItemMisionSimple::setCoordenada(const QGeoCoordinate &coordenada)
{
    if (_coordenada == coordenada) {
        return;
    }
    _coordenada = coordenada;
    emit itemModificado();
}

void ItemMisionSimple::setAltitud(double altitud)
{
    if (qFuzzyCompare(_altitud, altitud)) {
        return;
    }
    _altitud = altitud;
    emit itemModificado();
}

void ItemMisionSimple::setVelocidad(double velocidad)
{
    if (qFuzzyCompare(_velocidad, velocidad)) {
        return;
    }
    _velocidad = velocidad;
    emit itemModificado();
}

QList<QByteArray> ItemMisionSimple::generarTramas(quint8 idSistema, quint8 idComponente) const
{
    QList<QByteArray> tramas;
    tramas.append(FabricaTramasMAVLink::itemMisionInt(
        idSistema, idComponente,
        static_cast<quint16>(indice()), comando(), 3 /*GLOBAL_RELATIVE_ALT*/,
        static_cast<qint32>(_coordenada.latitude() * 1e7),
        static_cast<qint32>(_coordenada.longitude() * 1e7),
        static_cast<float>(_altitud),
        0, 0, static_cast<float>(_velocidad), 0));
    return tramas;
}
