// ============================================================================
//  GestorParametros: catálogo de parámetros del vehículo.
//  Administra los parámetros recibidos por el protocolo y expone un grupo de
//  hechos para la interfaz de configuración.
// ============================================================================

#ifndef GESTORPARAMETROS_H
#define GESTORPARAMETROS_H

#include <QObject>
#include <QMap>

#include "FactSystem/GrupoHechos.h"

class GestorParametros : public QObject
{
    Q_OBJECT

public:
    explicit GestorParametros(QObject *parent = nullptr);

    /// Actualiza el valor de un parámetro recibido del vehículo.
    void actualizarParametro(const QString &nombre, float valor, quint8 tipo);

    /// Devuelve el valor de un parámetro o el valor por defecto.
    float valor(const QString &nombre, float valorDefecto = 0.0f) const;

    /// Registra un parámetro en la configuración y lo expone como hecho.
    void registrarParametro(const QString &nombre, float valorDefecto,
                            const QString &unidad = QString(),
                            const QString &descripcion = QString());

    /// Cantidad de parámetros conocidos.
    Q_INVOKABLE int cantidadParametros() const { return _parametros.size(); }

    /// Grupo de hechos con todos los parámetros (para la interfaz).
    GrupoHechos *grupoHechos() { return &_grupoHechos; }

    Q_SIGNAL void parametroActualizado(const QString &nombre, float valor);
    Q_SIGNAL void todosParametrosRecibidos();

private:
    QMap<QString, float> _parametros;
    GrupoHechos          _grupoHechos;
};

#endif // GESTORPARAMETROS_H
