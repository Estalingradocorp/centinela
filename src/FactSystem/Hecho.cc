#include "FactSystem/Hecho.h"

Hecho::Hecho(const QString &nombre,
             TipoHecho tipo,
             const QVariant &valorDefecto,
             const QString &unidad,
             const QString &descripcion,
             QObject *parent)
    : QObject(parent)
    , _nombre(nombre)
    , _tipo(tipo)
    , _valorDefecto(valorDefecto)
    , _unidad(unidad)
    , _descripcion(descripcion)
    , _valor(valorDefecto)
{
}

void Hecho::setValor(const QVariant &valor)
{
    QVariant normalizado;
    if (!_validar(valor, &normalizado)) {
        return;
    }
    if (normalizado == _valor) {
        return;
    }
    _valor = normalizado;
    emit valorCambiado(_valor);
    emit modificadoCambiado();
}

void Hecho::restablecer()
{
    if (_valor != _valorDefecto) {
        _valor = _valorDefecto;
        emit valorCambiado(_valor);
        emit modificadoCambiado();
    }
}

bool Hecho::esValido() const
{
    QVariant normalizado;
    return _validar(_valor, &normalizado);
}

void Hecho::establecerGrupo(GrupoHechos *grupo)
{
    _grupo = grupo;
}

bool Hecho::_validar(const QVariant &valor, QVariant *normalizado) const
{
    switch (_tipo) {
    case Entero: {
        bool ok = false;
        const int entero = valor.toInt(&ok);
        if (!ok) {
            return false;
        }
        *normalizado = entero;
        return true;
    }
    case Flotante: {
        bool ok = false;
        const double flotante = valor.toDouble(&ok);
        if (!ok) {
            return false;
        }
        *normalizado = flotante;
        return true;
    }
    case Booleano:
        *normalizado = valor.toBool();
        return true;
    case Texto:
        *normalizado = valor.toString();
        return true;
    case Enumeracion: {
        bool ok = false;
        const int indice = valor.toInt(&ok);
        if (!ok) {
            return false;
        }
        *normalizado = indice;
        return true;
    }
    }
    return false;
}
