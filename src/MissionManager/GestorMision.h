// ============================================================================
//  GestorMision: controlador del plan de vuelo de un vehículo.
//
//  Modela la misión como una lista de elementos (simples y complejos) y la
//  expone a QML mediante un modelo. También genera la secuencia de comandos
//  MAVLink para enviar la misión al vehículo.
// ============================================================================

#ifndef GESTORMISION_H
#define GESTORMISION_H

#include <QAbstractListModel>

#include "MissionManager/ItemMision.h"

class GestorMision : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        RolIndice = Qt::UserRole + 1,
        RolDescripcion,
        RolCoordenada,
        RolEsComplejo,
        RolPuntos
    };

    explicit GestorMision(QObject *parent = nullptr);

    /// Agrega un elemento al final del plan.
    void agregarItem(ItemMision *item);

    /// Elimina el elemento en el índice indicado.
    Q_INVOKABLE bool eliminarItem(int indice);

    /// Devuelve el elemento en el índice indicado.
    ItemMision *item(int indice) const;

    /// Cantidad de elementos del plan.
    Q_INVOKABLE int cantidadItems() const { return _items.size(); }

    /// Reemplaza la posición de un elemento en la lista.
    Q_INVOKABLE bool moverItem(int indiceOrigen, int indiceDestino);

    /// Total de comandos MAVLink que generará el plan (contando expansiones).
    Q_INVOKABLE int cantidadComandos() const;

    /// Genera todas las tramas de la misión para el vehículo indicado.
    QList<QByteArray> generarTramas(quint8 idSistema, quint8 idComponente) const;

    /// Distancia total aproximada del plan en metros.
    Q_INVOKABLE double distanciaTotalMetros() const;

    /// Crea un plan de ejemplo (para demostración y pruebas).
    Q_INVOKABLE void cargarPlanEjemplo();

    /// Limpia el plan.
    Q_INVOKABLE void limpiar();

    // --- Métodos de edición accesibles desde QML ---------------------------
    Q_INVOKABLE void agregarWaypoint(double latitud, double longitud, double altitud = 100.0);
    Q_INVOKABLE void agregarDespegue(double latitud, double longitud, double altitud = 0.0);
    Q_INVOKABLE void agregarRetorno(double latitud, double longitud);
    Q_INVOKABLE void agregarRelevamiento(double lat1, double lon1, double lat2, double lon2);
    Q_INVOKABLE void agregarAterrizaje(double latitud, double longitud);

    /// Nombre legible del elemento en el índice indicado.
    Q_INVOKABLE QString descripcionItem(int indice) const;

    Q_SIGNAL void planModificado();

    // --- Modelo --------------------------------------------------------
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &indice, int rol = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    void _renumerar();
    void _notificarTodo();

    QList<ItemMision*> _items;
};

#endif // GESTORMISION_H
