// ============================================================================
//  EnlaceUDP: enlace de red por datagramas UDP.
//  Es el transporte más habitual con autopilotos (puerto 14550).
// ============================================================================

#ifndef ENLACEUDP_H
#define ENLACEUDP_H

#include <QUdpSocket>

#include "Comms/EnlaceInterfaz.h"

class EnlaceUDP : public EnlaceInterfaz
{
    Q_OBJECT

public:
    explicit EnlaceUDP(GestorEnlaces *gestor,
                       const QString &direccionRemota = QStringLiteral("127.0.0.1"),
                       quint16 puertoLocal = 14550,
                       quint16 puertoRemoto = 14550,
                       QObject *parent = nullptr);

    QString nombre() const override;
    TipoEnlace tipoEnlace() const override { return Red; }
    bool estaConectado() const override;
    bool conectar() override;
    void desconectar() override;
    qint64 escribir(const QByteArray &datos) override;

    QString direccionRemota() const { return _direccionRemota; }
    quint16 puertoLocal() const { return _puertoLocal; }
    quint16 puertoRemoto() const { return _puertoRemoto; }

private:
    void _recibirDatos();

    QUdpSocket *_socket = nullptr;
    QString     _direccionRemota;
    quint16     _puertoLocal;
    quint16     _puertoRemoto;
    bool        _conectado = false;
};

#endif // ENLACEUDP_H
