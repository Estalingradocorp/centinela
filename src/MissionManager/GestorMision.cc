#include "MissionManager/GestorMision.h"

#include <QtMath>

#include "MissionManager/ItemAterrizaje.h"
#include "MissionManager/ItemMisionSimple.h"
#include "MissionManager/ItemRelevamiento.h"

GestorMision::GestorMision(QObject *parent)
    : QAbstractListModel(parent)
{
}

void GestorMision::agregarItem(ItemMision *item)
{
    if (!item) {
        return;
    }
    const int fila = _items.size();
    beginInsertRows(QModelIndex(), fila, fila);
    item->setParent(this);
    _items.append(item);
    endInsertRows();
    _renumerar();
    emit planModificado();
}

bool GestorMision::eliminarItem(int indice)
{
    if (indice < 0 || indice >= _items.size()) {
        return false;
    }
    beginRemoveRows(QModelIndex(), indice, indice);
    ItemMision *item = _items.takeAt(indice);
    item->deleteLater();
    endRemoveRows();
    _renumerar();
    emit planModificado();
    return true;
}

ItemMision *GestorMision::item(int indice) const
{
    if (indice < 0 || indice >= _items.size()) {
        return nullptr;
    }
    return _items.at(indice);
}

bool GestorMision::moverItem(int indiceOrigen, int indiceDestino)
{
    if (indiceOrigen < 0 || indiceOrigen >= _items.size() ||
        indiceDestino < 0 || indiceDestino >= _items.size() ||
        indiceOrigen == indiceDestino) {
        return false;
    }
    beginMoveRows(QModelIndex(), indiceOrigen, indiceOrigen,
                  QModelIndex(), indiceDestino > indiceOrigen ? indiceDestino + 1 : indiceDestino);
    _items.move(indiceOrigen, indiceDestino);
    endMoveRows();
    _renumerar();
    emit planModificado();
    return true;
}

int GestorMision::cantidadComandos() const
{
    int total = 0;
    for (const ItemMision *item : _items) {
        total += item->generarTramas(0, 0).size();
    }
    return total;
}

QList<QByteArray> GestorMision::generarTramas(quint8 idSistema, quint8 idComponente) const
{
    QList<QByteArray> tramas;
    for (ItemMision *item : _items) {
        tramas.append(item->generarTramas(idSistema, idComponente));
    }
    return tramas;
}

double GestorMision::distanciaTotalMetros() const
{
    double total = 0.0;
    QGeoCoordinate anterior;
    for (const ItemMision *item : _items) {
        const QGeoCoordinate punto = item->coordenada();
        if (punto.isValid() && anterior.isValid()) {
            total += anterior.distanceTo(punto);
        }
        anterior = punto;
    }
    return total;
}

void GestorMision::cargarPlanEjemplo()
{
    limpiar();

    // Punto base cerca de Guadalajara, México.
    const QGeoCoordinate base(20.659698, -103.349609);

    agregarItem(new ItemMisionSimple(16, base, 0, 8));      // Despegue
    agregarItem(new ItemMisionSimple(20, QGeoCoordinate(base.latitude() + 0.0008, base.longitude() + 0.0006), 100, 10));
    agregarItem(new ItemMisionSimple(20, QGeoCoordinate(base.latitude() + 0.0004, base.longitude() + 0.0016), 100, 10));
    agregarItem(new ItemMisionSimple(20, QGeoCoordinate(base.latitude() - 0.0006, base.longitude() + 0.0012), 90, 10));
    agregarItem(new ItemMisionSimple(20, QGeoCoordinate(base.latitude() - 0.0004, base.longitude() - 0.0004), 90, 10));

    // Relevamiento de un área poligonal.
    ItemRelevamiento *relevamiento = new ItemRelevamiento;
    relevamiento->establecerPoligono({
        QGeoCoordinate(base.latitude() + 0.0016, base.longitude() - 0.0010),
        QGeoCoordinate(base.latitude() + 0.0016, base.longitude() + 0.0008),
        QGeoCoordinate(base.latitude() + 0.0002, base.longitude() + 0.0010),
        QGeoCoordinate(base.latitude() + 0.0002, base.longitude() - 0.0008),
    });
    relevamiento->setAltitud(100);
    relevamiento->setEspaciamiento(30);
    agregarItem(relevamiento);

    // Retorno y aterrizaje.
    agregarItem(new ItemMisionSimple(95, base, 0, 8));      // RTL
    agregarItem(new ItemAterrizaje);

    // El patrón de aterrizaje se posiciona sobre la base.
    ItemMisionComplejo *aterrizaje = qobject_cast<ItemMisionComplejo*>(_items.last());
    if (aterrizaje) {
        aterrizaje->establecerPoligono({ base });
    }
}

void GestorMision::agregarWaypoint(double latitud, double longitud, double altitud)
{
    agregarItem(new ItemMisionSimple(20, QGeoCoordinate(latitud, longitud), altitud, 10.0));
}

void GestorMision::agregarDespegue(double latitud, double longitud, double altitud)
{
    agregarItem(new ItemMisionSimple(16, QGeoCoordinate(latitud, longitud), altitud, 8.0));
}

void GestorMision::agregarRetorno(double latitud, double longitud)
{
    agregarItem(new ItemMisionSimple(95, QGeoCoordinate(latitud, longitud), 0.0, 8.0));
}

void GestorMision::agregarRelevamiento(double lat1, double lon1, double lat2, double lon2)
{
    ItemRelevamiento *relevamiento = new ItemRelevamiento;
    relevamiento->establecerPoligono({
        QGeoCoordinate(lat1, lon1),
        QGeoCoordinate(lat1, lon2),
        QGeoCoordinate(lat2, lon2),
        QGeoCoordinate(lat2, lon1),
    });
    relevamiento->setAltitud(100);
    relevamiento->setEspaciamiento(30);
    agregarItem(relevamiento);
}

void GestorMision::agregarAterrizaje(double latitud, double longitud)
{
    ItemAterrizaje *aterrizaje = new ItemAterrizaje;
    aterrizaje->establecerPoligono({ QGeoCoordinate(latitud, longitud) });
    agregarItem(aterrizaje);
}

QString GestorMision::descripcionItem(int indice) const
{
    const ItemMision *item = this->item(indice);
    return item ? item->descripcionComando() : QString();
}

void GestorMision::limpiar()
{
    if (_items.isEmpty()) {
        return;
    }
    beginResetModel();
    for (ItemMision *item : _items) {
        item->deleteLater();
    }
    _items.clear();
    endResetModel();
    emit planModificado();
}

int GestorMision::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return _items.size();
}

QVariant GestorMision::data(const QModelIndex &indice, int rol) const
{
    if (!indice.isValid() || indice.row() < 0 || indice.row() >= _items.size()) {
        return QVariant();
    }
    const ItemMision *item = _items.at(indice.row());
    switch (rol) {
    case RolIndice:       return item->indice();
    case RolDescripcion:  return item->descripcionComando();
    case RolCoordenada:   return QVariant::fromValue(item->coordenada());
    case RolEsComplejo:   return item->esComplejo();
    case RolPuntos:       return QVariant::fromValue(item->puntos());
    default:              return QVariant();
    }
}

QHash<int, QByteArray> GestorMision::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[RolIndice]      = "indice";
    roles[RolDescripcion] = "descripcion";
    roles[RolCoordenada]  = "coordenada";
    roles[RolEsComplejo]  = "esComplejo";
    roles[RolPuntos]      = "puntos";
    return roles;
}

void GestorMision::_renumerar()
{
    for (int i = 0; i < _items.size(); ++i) {
        _items.at(i)->establecerIndice(i);
    }
}

void GestorMision::_notificarTodo()
{
    if (!_items.isEmpty()) {
        emit dataChanged(index(0, 0), index(_items.size() - 1, 0));
    }
}
