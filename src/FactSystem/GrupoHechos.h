// ============================================================================
//  GrupoHechos: agrupación de hechos relacionados.
//  Permite exponer a QML una lista de hechos (p. ej. todos los parámetros de
//  un vehículo o los ajustes de una misión) mediante un modelo consultable.
// ============================================================================

#ifndef GRUPOHECHOS_H
#define GRUPOHECHOS_H

#include <QObject>
#include <QHash>
#include <QAbstractListModel>

#include "FactSystem/Hecho.h"

class GrupoHechos : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        RolNombre = Qt::UserRole + 1,
        RolValor,
        RolUnidad,
        RolDescripcion,
        RolTipo,
        RolModificado
    };

    explicit GrupoHechos(const QString &nombre, QObject *parent = nullptr);

    QString nombre() const { return _nombre; }

    /// Agrega un hecho ya creado; el grupo pasa a ser su propietario.
    void agregarHecho(Hecho *hecho);

    /// Crea y registra un hecho de forma conveniente.
    Hecho *crearHecho(const QString &nombre,
                      Hecho::TipoHecho tipo,
                      const QVariant &valorDefecto,
                      const QString &unidad = QString(),
                      const QString &descripcion = QString());

    /// Devuelve el hecho con el nombre indicado, o nulo si no existe.
    Hecho *hecho(const QString &nombre) const;

    /// Valor del hecho indicado.
    QVariant valor(const QString &nombre) const;

    /// Establece el valor del hecho indicado.
    void setValor(const QString &nombre, const QVariant &valor);

    /// Número de hechos.
    Q_INVOKABLE int cantidad() const { return _hechos.size(); }

    Q_INVOKABLE QVariant valorPorIndice(int indice) const;
    Q_INVOKABLE QString nombrePorIndice(int indice) const;

    // --- Implementación del modelo --------------------------------------
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &indice, int rol = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    void _conectarHecho(Hecho *hecho);

    QString           _nombre;
    QList<Hecho*>     _hechos;
    QHash<QString, Hecho*> _porNombre;
};

#endif // GRUPOHECHOS_H
