#include "Vehicle/GestorMultiVehiculo.h"

#include <QDebug>

#include "Comms/GestorEnlaces.h"
#include "FirmwarePlugin/FabricaPluginFirmware.h"
#include "FirmwarePlugin/PluginFirmware.h"
#include "Vehicle/Vehiculo.h"

GestorMultiVehiculo::GestorMultiVehiculo(GestorEnlaces *gestorEnlaces, QObject *parent)
    : QObject(parent)
    , _gestorEnlaces(gestorEnlaces)
{
    ProtocoloMAVLink *protocolo = _gestorEnlaces ? _gestorEnlaces->protocolo() : nullptr;
    if (protocolo) {
        QObject::connect(protocolo, &ProtocoloMAVLink::latidoRecibido,
                         this, &GestorMultiVehiculo::_procesarLatido);
        QObject::connect(protocolo, &ProtocoloMAVLink::mensajeRecibido,
                         this, &GestorMultiVehiculo::_procesarMensaje);
    }
}

Vehiculo *GestorMultiVehiculo::vehiculoPorId(quint8 idSistema) const
{
    for (Vehiculo *vehiculo : _vehiculos) {
        if (vehiculo->idSistema() == idSistema) {
            return vehiculo;
        }
    }
    return nullptr;
}

void GestorMultiVehiculo::seleccionarVehiculoActivo(Vehiculo *vehiculo)
{
    if (_vehiculoActivo == vehiculo) {
        return;
    }
    _vehiculoActivo = vehiculo;
    emit vehiculoActivoCambiado();
}

void GestorMultiVehiculo::_procesarLatido(const MensajeMAVLink &mensaje)
{
    Vehiculo *vehiculo = vehiculoPorId(mensaje.idSistema);
    if (!vehiculo) {
        // Nuevo vehículo detectado: se crea y se asocia a su plugin de firmware.
        vehiculo = new Vehiculo(mensaje.idSistema, mensaje.idComponente, this, this);
        _vehiculos.append(vehiculo);

        // La fábrica asigna el plugin según el tipo de autopiloto del latido.
        _fabrica = qobject_cast<FabricaPluginFirmware*>(parent());
        if (!_fabrica) {
            QObject *padre = qobject_cast<QObject*>(parent());
            if (padre) {
                _fabrica = padre->findChild<FabricaPluginFirmware*>();
            }
        }
        if (_fabrica) {
            vehiculo->establecerPluginFirmware(_fabrica->crearPlugin(mensaje));
        }

        QObject::connect(vehiculo, &Vehiculo::latidoCambiado, this,
                         [this, vehiculo]() {
            if (!vehiculo->latidoVivo() && _vehiculos.contains(vehiculo)) {
                _vehiculos.removeAll(vehiculo);
                const quint8 id = vehiculo->idSistema();
                vehiculo->deleteLater();
                if (_vehiculoActivo == vehiculo) {
                    _vehiculoActivo = nullptr;
                    emit vehiculoActivoCambiado();
                }
                emit vehiculoEliminado(id);
                emit listaVehiculosCambiada();
            }
        });

        emit vehiculoAgregado(vehiculo);
        emit listaVehiculosCambiada();

        qInfo().noquote() << QStringLiteral("Vehículo detectado: sistema %1 (%2)")
                                 .arg(vehiculo->idSistema()).arg(vehiculo->tipoVehiculoTexto());

        if (!_vehiculoActivo) {
            _vehiculoActivo = vehiculo;
            emit vehiculoActivoCambiado();
        }
    }

    if (vehiculo) {
        vehiculo->procesarMensaje(mensaje);
    }
}

void GestorMultiVehiculo::_procesarMensaje(const MensajeMAVLink &mensaje)
{
    // Los latidos ya se procesaron; el resto de mensajes se enrutan al vehículo.
    if (mensaje.idMensaje == MensajeMAV::CORAZON) {
        return;
    }
    Vehiculo *vehiculo = vehiculoPorId(mensaje.idSistema);
    if (vehiculo) {
        vehiculo->procesarMensaje(mensaje);
    }
}
