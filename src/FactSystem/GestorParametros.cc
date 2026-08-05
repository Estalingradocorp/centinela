#include "FactSystem/GestorParametros.h"

GestorParametros::GestorParametros(QObject *parent)
    : QObject(parent)
    , _grupoHechos(QStringLiteral("Parámetros"), this)
{
}

void GestorParametros::actualizarParametro(const QString &nombre, float valor, quint8 tipo)
{
    _parametros.insert(nombre, valor);
    Hecho *hecho = _grupoHechos.hecho(nombre);
    if (hecho) {
        hecho->setValor(valor);
    }
    emit parametroActualizado(nombre, valor);
}

float GestorParametros::valor(const QString &nombre, float valorDefecto) const
{
    return _parametros.value(nombre, valorDefecto);
}

void GestorParametros::registrarParametro(const QString &nombre, float valorDefecto,
                                          const QString &unidad,
                                          const QString &descripcion)
{
    if (_grupoHechos.hecho(nombre)) {
        return;
    }
    _grupoHechos.crearHecho(nombre, Hecho::Flotante, valorDefecto, unidad, descripcion);
}
