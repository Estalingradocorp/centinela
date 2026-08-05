// ============================================================================
//  GestorMultiVehiculo: gestión del ciclo de vida de los vehículos.
//  Crea un Vehiculo cuando llega un latido de un sistema desconocido y lo
//  elimina cuando deja de enviar datos. Expone el "vehículo activo" a QML.
// ============================================================================

#ifndef GESTORMULTIVEHICULO_H
#define GESTORMULTIVEHICULO_H

#include <QObject>
#include <QHash>

#include "Comms/ProtocoloMAVLink.h"
#include "Vehicle/Vehiculo.h"

class GestorEnlaces;
class Vehiculo;
class FabricaPluginFirmware;

class GestorMultiVehiculo : public QObject
{
    Q_OBJECT

    Q_PROPERTY(Vehiculo *vehiculoActivo READ vehiculoActivo NOTIFY vehiculoActivoCambiado)
    Q_PROPERTY(int cantidadVehiculos READ cantidadVehiculos NOTIFY listaVehiculosCambiada)

public:
    explicit GestorMultiVehiculo(GestorEnlaces *gestorEnlaces, QObject *parent = nullptr);

    /// Vehículo actualmente seleccionado en la interfaz.
    Vehiculo *vehiculoActivo() const { return _vehiculoActivo; }

    /// Lista de vehículos conectados.
    QList<Vehiculo*> vehiculos() const { return _vehiculos; }
    Q_INVOKABLE int cantidadVehiculos() const { return _vehiculos.size(); }

    /// Devuelve el vehículo con el id de sistema indicado.
    Vehiculo *vehiculoPorId(quint8 idSistema) const;

public Q_SLOTS:
    void seleccionarVehiculoActivo(Vehiculo *vehiculo);

Q_SIGNALS:
    void vehiculoAgregado(Vehiculo *vehiculo);
    void vehiculoEliminado(quint8 idSistema);
    void vehiculoActivoCambiado();
    void listaVehiculosCambiada();

private:
    void _procesarLatido(const MensajeMAVLink &mensaje);
    void _procesarMensaje(const MensajeMAVLink &mensaje);

    GestorEnlaces *_gestorEnlaces = nullptr;
    QList<Vehiculo*> _vehiculos;
    Vehiculo       *_vehiculoActivo = nullptr;
    FabricaPluginFirmware *_fabrica = nullptr;
};

#endif // GESTORMULTIVEHICULO_H
