// ============================================================================
//  ItemAterrizaje: patrón de aterrizaje automático.
//  Genera una aproximación en línea recta hacia un punto de aterrizaje.
// ============================================================================

#ifndef ITEMATERRIZAJE_H
#define ITEMATERRIZAJE_H

#include "MissionManager/ItemMisionComplejo.h"

class ItemAterrizaje : public ItemMisionComplejo
{
    Q_OBJECT

    Q_PROPERTY(double distanciaAproximacion READ distanciaAproximacion WRITE setDistanciaAproximacion NOTIFY itemModificado)
    Q_PROPERTY(double rumboAproximacion READ rumboAproximacion WRITE setRumboAproximacion NOTIFY itemModificado)

public:
    explicit ItemAterrizaje(QObject *parent = nullptr);

    QString descripcionComando() const override { return QStringLiteral("Patrón de aterrizaje"); }
    bool esComplejo() const override { return true; }

    double distanciaAproximacion() const { return _distanciaAproximacion; }
    void setDistanciaAproximacion(double distancia);

    double rumboAproximacion() const { return _rumboAproximacion; }
    void setRumboAproximacion(double rumbo);

    QList<QGeoCoordinate> generarCuadricula() const override;
    QList<QByteArray> generarTramas(quint8 idSistema, quint8 idComponente) const override;

private:
    double _distanciaAproximacion = 100.0;
    double _rumboAproximacion = 0.0;
};

#endif // ITEMATERRIZAJE_H
