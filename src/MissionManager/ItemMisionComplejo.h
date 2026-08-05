// ============================================================================
//  ItemMisionComplejo: base de los elementos que generan varios waypoints.
//  Ejemplos: relevamiento de área, pasillo de reconocimiento, patrón de
//  aterrizaje. El elemento se dibuja en el mapa como una unidad y expande su
//  secuencia de comandos al sincronizar con el vehículo.
// ============================================================================

#ifndef ITEMMISIONCOMPLEJO_H
#define ITEMMISIONCOMPLEJO_H

#include "MissionManager/ItemMision.h"

class ItemMisionComplejo : public ItemMision
{
    Q_OBJECT

    Q_PROPERTY(QList<QGeoCoordinate> poligono READ poligono NOTIFY itemModificado)
    Q_PROPERTY(double altitudRelevamiento READ altitud WRITE setAltitud NOTIFY itemModificado)

public:
    explicit ItemMisionComplejo(quint16 comando, QObject *parent = nullptr);

    QList<QGeoCoordinate> poligono() const { return _poligono; }
    void establecerPoligono(const QList<QGeoCoordinate> &poligono);

    double altitud() const { return _altitud; }
    void setAltitud(double altitud);

    /// Centro aproximado del área.
    QGeoCoordinate coordenada() const override;

    /// Puntos del contorno del área.
    QList<QGeoCoordinate> puntos() const override;

    /// Genera la cuadrícula de waypoints del relevamiento.
    virtual QList<QGeoCoordinate> generarCuadricula() const = 0;

    /// Devuelve el punto central del polígono.
    static QGeoCoordinate centroDe(const QList<QGeoCoordinate> &poligono);

protected:
    QList<QGeoCoordinate> _poligono;
    double _altitud = 100.0;
    double _espaciamiento = 10.0;
};

#endif // ITEMMISIONCOMPLEJO_H
