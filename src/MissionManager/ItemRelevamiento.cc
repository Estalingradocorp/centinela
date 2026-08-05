#include "MissionManager/ItemRelevamiento.h"

#include <algorithm>
#include <QtMath>

#include "Comms/FabricaTramasMAVLink.h"

ItemRelevamiento::ItemRelevamiento(QObject *parent)
    : ItemMisionComplejo(5100 /* espacio reservado al usuario */, parent)
{
}

void ItemRelevamiento::setEspaciamiento(double espaciamiento)
{
    if (qFuzzyCompare(_espaciamiento, espaciamiento)) {
        return;
    }
    _espaciamiento = espaciamiento;
    emit itemModificado();
}

void ItemRelevamiento::setAngulo(int angulo)
{
    if (_angulo == angulo) {
        return;
    }
    _angulo = angulo;
    emit itemModificado();
}

QList<QGeoCoordinate> ItemRelevamiento::generarCuadricula() const
{
    QList<QGeoCoordinate> resultado;

    if (_poligono.size() < 3) {
        // Área insuficiente: se devuelve el centro para que el plan sea válido.
        if (!_poligono.isEmpty()) {
            resultado.append(coordenada());
        }
        return resultado;
    }

    const QGeoCoordinate c0 = _poligono.first();
    double minLat = c0.latitude();
    double maxLat = c0.latitude();
    double minLon = c0.longitude();
    double maxLon = c0.longitude();
    for (const QGeoCoordinate &p : _poligono) {
        minLat = qMin(minLat, p.latitude());
        maxLat = qMax(maxLat, p.latitude());
        minLon = qMin(minLon, p.longitude());
        maxLon = qMax(maxLon, p.longitude());
    }

    // Conversión aproximada: 1 grado de latitud ≈ 111 km.
    const double pasoLat = _espaciamiento / 111320.0;
    const double pasoLon = _espaciamiento / (111320.0 * qCos(qDegreesToRadians(c0.latitude())));

    const double rad = qDegreesToRadians(static_cast<double>(_angulo));
    const double pasoX = qAbs(qCos(rad) * pasoLon) + qAbs(qSin(rad) * pasoLat);
    const double pasoY = qAbs(qSin(rad) * pasoLon) + qAbs(qCos(rad) * pasoLat);

    int fila = 0;
    for (double lat = minLat; lat <= maxLat; lat += qMax(pasoY, 1e-9)) {
        const bool sentidoIda = (fila % 2 == 0);
        QList<double> lons;
        for (double lon = minLon; lon <= maxLon; lon += qMax(pasoX, 1e-9)) {
            lons.append(lon);
        }
        if (lons.isEmpty()) {
            continue;
        }
        if (!sentidoIda) {
            std::reverse(lons.begin(), lons.end());
        }
        for (double lon : lons) {
            resultado.append(QGeoCoordinate(lat, lon));
        }
        ++fila;
    }

    return resultado;
}

QList<QByteArray> ItemRelevamiento::generarTramas(quint8 idSistema, quint8 idComponente) const
{
    QList<QByteArray> tramas;
    const QList<QGeoCoordinate> cuadricula = generarCuadricula();
    for (int i = 0; i < cuadricula.size(); ++i) {
        tramas.append(FabricaTramasMAVLink::itemMisionInt(
            idSistema, idComponente,
            static_cast<quint16>(indice() + i), 16 /*NAV_WAYPOINT*/, 3,
            static_cast<qint32>(cuadricula.at(i).latitude() * 1e7),
            static_cast<qint32>(cuadricula.at(i).longitude() * 1e7),
            static_cast<float>(_altitud)));
    }
    return tramas;
}
