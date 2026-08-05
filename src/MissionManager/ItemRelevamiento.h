// ============================================================================
//  ItemRelevamiento: misión compleja de relevamiento aéreo.
//  Genera una cuadrícula de pasadas en paralelo dentro de un área poligonal.
// ============================================================================

#ifndef ITEMRELEVAMIENTO_H
#define ITEMRELEVAMIENTO_H

#include "MissionManager/ItemMisionComplejo.h"

class ItemRelevamiento : public ItemMisionComplejo
{
    Q_OBJECT

    Q_PROPERTY(double espaciamientoPasadas READ espaciamiento WRITE setEspaciamiento NOTIFY itemModificado)
    Q_PROPERTY(int anguloRelevamiento READ angulo WRITE setAngulo NOTIFY itemModificado)

public:
    explicit ItemRelevamiento(QObject *parent = nullptr);

    QString descripcionComando() const override { return QStringLiteral("Relevamiento de área"); }
    bool esComplejo() const override { return true; }

    double espaciamiento() const { return _espaciamiento; }
    void setEspaciamiento(double espaciamiento);

    int angulo() const { return _angulo; }
    void setAngulo(int angulo);

    QList<QGeoCoordinate> generarCuadricula() const override;
    QList<QByteArray> generarTramas(quint8 idSistema, quint8 idComponente) const override;

private:
    int _angulo = 0;
};

#endif // ITEMRELEVAMIENTO_H
