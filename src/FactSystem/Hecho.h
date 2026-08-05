// ============================================================================
//  Hecho: propiedad tipada observable, núcleo del sistema de datos.
//
//  Inspirado en el sistema de hechos de las estaciones de control modernas:
//  cualquier valor configurable o telemétrico se modela como un "hecho" con
//  metadatos (unidades, rango, valor por defecto) y notificaciones de cambio.
//  Así, la interfaz QML se enlaza a hechos sin conocer su origen.
// ============================================================================

#ifndef HECHO_H
#define HECHO_H

#include <QObject>
#include <QVariant>

class GrupoHechos;

class Hecho : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString nombre READ nombre CONSTANT)
    Q_PROPERTY(QString unidad READ unidad CONSTANT)
    Q_PROPERTY(QString descripcion READ descripcion CONSTANT)
    Q_PROPERTY(QVariant valor READ valor WRITE setValor NOTIFY valorCambiado)
    Q_PROPERTY(QVariant valorDefecto READ valorDefecto CONSTANT)
    Q_PROPERTY(bool modificado READ estaModificado NOTIFY modificadoCambiado)

public:
    enum TipoHecho {
        Entero,
        Flotante,
        Booleano,
        Texto,
        Enumeracion
    };
    Q_ENUM(TipoHecho)

    Hecho(const QString &nombre,
          TipoHecho tipo,
          const QVariant &valorDefecto,
          const QString &unidad = QString(),
          const QString &descripcion = QString(),
          QObject *parent = nullptr);

    QString nombre() const { return _nombre; }
    QString unidad() const { return _unidad; }
    QString descripcion() const { return _descripcion; }
    TipoHecho tipo() const { return _tipo; }
    QVariant valor() const { return _valor; }
    QVariant valorDefecto() const { return _valorDefecto; }
    bool estaModificado() const { return _valor != _valorDefecto; }

    /// Grupo propietario de este hecho.
    GrupoHechos *grupo() const { return _grupo; }
    void establecerGrupo(GrupoHechos *grupo);

    Q_INVOKABLE bool esValido() const;

public Q_SLOTS:
    void setValor(const QVariant &valor);

    /// Restablece el hecho a su valor por defecto.
    Q_INVOKABLE void restablecer();

Q_SIGNALS:
    void valorCambiado(const QVariant &valor);
    void modificadoCambiado();

private:
    bool _validar(const QVariant &valor, QVariant *normalizado) const;

    QString     _nombre;
    TipoHecho   _tipo;
    QVariant    _valorDefecto;
    QString     _unidad;
    QString     _descripcion;
    QVariant    _valor;
    GrupoHechos *_grupo = nullptr;
};

#endif // HECHO_H
