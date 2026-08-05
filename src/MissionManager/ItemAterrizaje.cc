#include "MissionManager/ItemAterrizaje.h"

#include <QtMath>

#include "Comms/FabricaTramasMAVLink.h"

ItemAterrizaje::ItemAterrizaje(QObject *parent)
    : ItemMisionComplejo(5101 /* espacio reservado al usuario */, parent)
{
}

void ItemAterrizaje::setDistanciaAproximacion(double distancia)
{
    if (qFuzzyCompare(_distanciaAproximacion, distancia)) {
        return;
    }
    _distanciaAproximacion = distancia;
    emit itemModificado();
}

void ItemAterrizaje::setRumboAproximacion(double rumbo)
{
    if (qFuzzyCompare(_rumboAproximacion, rumbo)) {
        return;
    }
    _rumboAproximacion = rumbo;
    emit itemModificado();
}

QList<QGeoCoordinate> ItemAterrizaje::generarCuadricula() const
{
    QList<QGeoCoordinate> resultado;
    const QGeoCoordinate destino = coordenada();
    if (!destino.isValid()) {
        return resultado;
    }

    // Punto de aproximación a "distancia" metros en el rumbo opuesto.
    const double rumboRad = qDegreesToRadians(_rumboAproximacion);
    const double desplazamientoLat = -(_distanciaAproximacion / 111320.0) * qCos(rumboRad);
    const double desplazamientoLon = -(_distanciaAproximacion /
                                       (111320.0 * qMax(qAbs(qCos(qDegreesToRadians(destino.latitude()))), 0.05))) *
                                     qSin(rumboRad);

    resultado.append(QGeoCoordinate(destino.latitude() + desplazamientoLat,
                                    destino.longitude() + desplazamientoLon));
    resultado.append(destino);
    return resultado;
}

QList<QByteArray> ItemAterrizaje::generarTramas(quint8 idSistema, quint8 idComponente) const
{
    QList<QByteArray> tramas;
    const QList<QGeoCoordinate> puntos = generarCuadricula();
    for (int i = 0; i < puntos.size(); ++i) {
        tramas.append(FabricaTramasMAVLink::itemMisionInt(
            idSistema, idComponente,
            static_cast<quint16>(indice() + i),
            i < puntos.size() - 1 ? 16 /*NAV_WAYPOINT*/ : 85 /*NAV_LAND*/,
            3,
            static_cast<qint32>(puntos.at(i).latitude() * 1e7),
            static_cast<qint32>(puntos.at(i).longitude() * 1e7),
            static_cast<float>(_altitud)));
    }
    return tramas;
}
