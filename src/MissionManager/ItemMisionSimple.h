// ============================================================================
//  ItemMisionSimple: un waypoint o comando único de la misión.
// ============================================================================

#ifndef ITEMMISIONSIMPLE_H
#define ITEMMISIONSIMPLE_H

#include "MissionManager/ItemMision.h"

class ItemMisionSimple : public ItemMision
{
    Q_OBJECT

    Q_PROPERTY(QGeoCoordinate coordenadaSimple READ coordenada WRITE setCoordenada NOTIFY itemModificado)
    Q_PROPERTY(double altitud READ altitud WRITE setAltitud NOTIFY itemModificado)
    Q_PROPERTY(double velocidad READ velocidad WRITE setVelocidad NOTIFY itemModificado)

public:
    ItemMisionSimple(quint16 comando,
                     const QGeoCoordinate &coordenada,
                     double altitud,
                     double velocidad,
                     QObject *parent = nullptr);

    QString descripcionComando() const override;
    QGeoCoordinate coordenada() const override { return _coordenada; }

    void setCoordenada(const QGeoCoordinate &coordenada);
    double altitud() const { return _altitud; }
    void setAltitud(double altitud);
    double velocidad() const { return _velocidad; }
    void setVelocidad(double velocidad);

    QList<QByteArray> generarTramas(quint8 idSistema, quint8 idComponente) const override;

private:
    QGeoCoordinate _coordenada;
    double _altitud = 100.0;
    double _velocidad = 10.0;
};

#endif // ITEMMISIONSIMPLE_H
