// ============================================================================
//  ItemMision: elemento base de un plan de vuelo.
//
//  Cada elemento representa un comando de misión (waypoint, despegue,
//  relevamiento, etc.). La jerarquía permite que los elementos simples y los
//  complejos compartan interfaz mientras mantienen comportamientos propios,
//  de forma análoga a la separación Simple/Complejo de las estaciones de
//  control modernas.
// ============================================================================

#ifndef ITEMMISION_H
#define ITEMMISION_H

#include <QObject>
#include <QGeoCoordinate>
#include <QAbstractListModel>

class GestorMision;

class ItemMision : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int indice READ indice CONSTANT)
    Q_PROPERTY(int comando READ comando CONSTANT)
    Q_PROPERTY(QString descripcionComando READ descripcionComando NOTIFY itemModificado)
    Q_PROPERTY(QGeoCoordinate coordenada READ coordenada NOTIFY itemModificado)
    Q_PROPERTY(bool esComplejo READ esComplejo CONSTANT)

public:
    explicit ItemMision(quint16 comando, QObject *parent = nullptr);

    int indice() const { return _indice; }
    void establecerIndice(int indice) { _indice = indice; }

    quint16 comando() const { return _comando; }
    virtual QString descripcionComando() const = 0;

    virtual QGeoCoordinate coordenada() const = 0;

    /// Indica si el elemento genera varios puntos (relevamiento, etc.).
    virtual bool esComplejo() const { return false; }

    /// Puntos que genera este elemento para dibujar sobre el mapa.
    virtual QList<QGeoCoordinate> puntos() const { return { coordenada() }; }

    /// Permite que el elemento genere su secuencia de comandos MAVLink.
    virtual QList<QByteArray> generarTramas(quint8 idSistema, quint8 idComponente) const = 0;

    Q_SIGNAL void itemModificado();

protected:
    int _indice = 0;
    quint16 _comando = 0;
};

#endif // ITEMMISION_H
