// ============================================================================
//  EnlaceSerial: enlace por puerto serie (radio módems y autopilotos USB).
// ============================================================================

#ifndef ENLASESERIAL_H
#define ENLASESERIAL_H

#include <QSerialPort>

#include "Comms/EnlaceInterfaz.h"

class EnlaceSerial : public EnlaceInterfaz
{
    Q_OBJECT

public:
    explicit EnlaceSerial(GestorEnlaces *gestor,
                          const QString &nombrePuerto = QStringLiteral("COM1"),
                          qint32 velocidad = 57600,
                          QObject *parent = nullptr);

    QString nombre() const override;
    TipoEnlace tipoEnlace() const override { return Serial; }
    bool estaConectado() const override;
    bool conectar() override;
    void desconectar() override;
    qint64 escribir(const QByteArray &datos) override;

    QString nombrePuerto() const { return _nombrePuerto; }
    qint32 velocidad() const { return _velocidad; }
    void setVelocidad(qint32 velocidad) { _velocidad = velocidad; }

    /// Lista de puertos serie disponibles en el sistema.
    Q_INVOKABLE static QStringList puertosDisponibles();

private:
    void _recibirDatos();

    QSerialPort *_puertoSerie = nullptr;
    QString      _nombrePuerto;
    qint32       _velocidad;
};

#endif // ENLASESERIAL_H
