// ============================================================================
//  EnlaceSimulado: vehículo virtual para desarrollo y demostración.
//  Genera telemetría MAVLink sintética (latido, posición, actitud, batería)
//  replicando el comportamiento de un cuadricóptero en vuelo simulado.
// ============================================================================

#ifndef ENLASESIMULADO_H
#define ENLASESIMULADO_H

#include <QTimer>

#include "Comms/EnlaceInterfaz.h"

class EnlaceSimulado : public EnlaceInterfaz
{
    Q_OBJECT

public:
    explicit EnlaceSimulado(GestorEnlaces *gestor,
                            quint8 idSistema = 1,
                            QObject *parent = nullptr);

    QString nombre() const override;
    TipoEnlace tipoEnlace() const override { return Simulado; }
    bool estaConectado() const override { return _conectado; }
    bool conectar() override;
    void desconectar() override;
    qint64 escribir(const QByteArray &datos) override;

    /// Latitud/longitud iniciales de la simulación (grados decimales).
    void establecerOrigen(double latitud, double longitud, double altitudMetros);

    /// Activa la simulación de despegue y vuelo en círculo.
    Q_INVOKABLE void iniciarVuelo();
    Q_INVOKABLE void detenerVuelo();

    /// Estado de vuelo de la simulación.
    Q_PROPERTY(bool enVuelo READ enVuelo NOTIFY estadoVueloCambiado)
    bool enVuelo() const { return _enVuelo; }

    Q_SIGNAL void estadoVueloCambiado();

private:
    void _generarTelemetria();
    void _actualizarPosicion();

    QTimer  *_temporizador = nullptr;
    bool     _conectado = false;
    bool     _enVuelo = false;
    quint8   _idSistema = 1;
    quint8   _idComponente = 1;

    double   _latitud = 20.677;    // zona de demostración (Guadalajara, MX)
    double   _longitud = -103.347;
    double   _altitud = 0.0;
    double   _altitudObjetivo = 120.0;
    double   _rumbo = 0.0;
    double   _radio = 0.0;
    double   _velocidad = 0.0;
    quint64  _secuencia = 0;
};

#endif // ENLASESIMULADO_H
