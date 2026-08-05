#include "MissionManager/ItemMisionComplejo.h"

#include <QtMath>

ItemMisionComplejo::ItemMisionComplejo(quint16 comando, QObject *parent)
    : ItemMision(comando, parent)
{
}

void ItemMisionComplejo::establecerPoligono(const QList<QGeoCoordinate> &poligono)
{
    _poligono = poligono;
    emit itemModificado();
}

void ItemMisionComplejo::setAltitud(double altitud)
{
    if (qFuzzyCompare(_altitud, altitud)) {
        return;
    }
    _altitud = altitud;
    emit itemModificado();
}

QGeoCoordinate ItemMisionComplejo::coordenada() const
{
    return centroDe(_poligono);
}

QList<QGeoCoordinate> ItemMisionComplejo::puntos() const
{
    return _poligono;
}

QGeoCoordinate ItemMisionComplejo::centroDe(const QList<QGeoCoordinate> &poligono)
{
    if (poligono.isEmpty()) {
        return QGeoCoordinate();
    }
    double lat = 0.0;
    double lon = 0.0;
    for (const QGeoCoordinate &punto : poligono) {
        lat += punto.latitude();
        lon += punto.longitude();
    }
    return QGeoCoordinate(lat / poligono.size(), lon / poligono.size());
}
