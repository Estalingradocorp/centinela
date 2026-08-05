#include "FactSystem/GrupoHechos.h"

#include <QDebug>

GrupoHechos::GrupoHechos(const QString &nombre, QObject *parent)
    : QAbstractListModel(parent)
    , _nombre(nombre)
{
}

void GrupoHechos::agregarHecho(Hecho *hecho)
{
    if (!hecho || _porNombre.contains(hecho->nombre())) {
        return;
    }
    const int fila = _hechos.size();
    beginInsertRows(QModelIndex(), fila, fila);
    _hechos.append(hecho);
    _porNombre.insert(hecho->nombre(), hecho);
    endInsertRows();
    _conectarHecho(hecho);
}

Hecho *GrupoHechos::crearHecho(const QString &nombre,
                               Hecho::TipoHecho tipo,
                               const QVariant &valorDefecto,
                               const QString &unidad,
                               const QString &descripcion)
{
    Hecho *hecho = new Hecho(nombre, tipo, valorDefecto, unidad, descripcion, this);
    agregarHecho(hecho);
    return hecho;
}

Hecho *GrupoHechos::hecho(const QString &nombre) const
{
    return _porNombre.value(nombre, nullptr);
}

QVariant GrupoHechos::valor(const QString &nombre) const
{
    Hecho *h = hecho(nombre);
    return h ? h->valor() : QVariant();
}

void GrupoHechos::setValor(const QString &nombre, const QVariant &valor)
{
    Hecho *h = hecho(nombre);
    if (h) {
        h->setValor(valor);
    }
}

QVariant GrupoHechos::valorPorIndice(int indice) const
{
    if (indice < 0 || indice >= _hechos.size()) {
        return QVariant();
    }
    return _hechos.at(indice)->valor();
}

QString GrupoHechos::nombrePorIndice(int indice) const
{
    if (indice < 0 || indice >= _hechos.size()) {
        return QString();
    }
    return _hechos.at(indice)->nombre();
}

int GrupoHechos::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return _hechos.size();
}

QVariant GrupoHechos::data(const QModelIndex &indice, int rol) const
{
    if (!indice.isValid() || indice.row() < 0 || indice.row() >= _hechos.size()) {
        return QVariant();
    }
    const Hecho *h = _hechos.at(indice.row());
    switch (rol) {
    case RolNombre:     return h->nombre();
    case RolValor:      return h->valor();
    case RolUnidad:     return h->unidad();
    case RolDescripcion: return h->descripcion();
    case RolTipo:       return static_cast<int>(h->tipo());
    case RolModificado: return h->estaModificado();
    default:            return QVariant();
    }
}

QHash<int, QByteArray> GrupoHechos::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[RolNombre]      = "nombre";
    roles[RolValor]       = "valor";
    roles[RolUnidad]      = "unidad";
    roles[RolDescripcion] = "descripcion";
    roles[RolTipo]        = "tipo";
    roles[RolModificado]  = "modificado";
    return roles;
}

void GrupoHechos::_conectarHecho(Hecho *hecho)
{
    QObject::connect(hecho, &Hecho::valorCambiado, this, [this, hecho](const QVariant &) {
        const int fila = _hechos.indexOf(hecho);
        if (fila >= 0) {
            const QModelIndex indice = index(fila, 0);
            emit dataChanged(indice, indice, { RolValor, RolModificado });
        }
    });
}
