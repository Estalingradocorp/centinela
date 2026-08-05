// ============================================================================
//  EnlaceTCP: enlace de red por conexión TCP orientada a flujo.
// ============================================================================

#ifndef ENLACETCP_H
#define ENLACETCP_H

#include <QTcpSocket>

#include "Comms/EnlaceInterfaz.h"

class EnlaceTCP : public EnlaceInterfaz
{
    Q_OBJECT

public:
    explicit EnlaceTCP(GestorEnlaces *gestor,
                       const QString &servidor = QStringLiteral("127.0.0.1"),
                       quint16 puerto = 5760,
                       QObject *parent = nullptr);

    QString nombre() const override;
    TipoEnlace tipoEnlace() const override { return Red; }
    bool estaConectado() const override;
    bool conectar() override;
    void desconectar() override;
    qint64 escribir(const QByteArray &datos) override;

    QString servidor() const { return _servidor; }
    quint16 puerto() const { return _puerto; }

private:
    void _recibirDatos();
    void _estadoCambiado(QAbstractSocket::SocketState estado);

    QTcpSocket *_socket = nullptr;
    QString     _servidor;
    quint16     _puerto;
};

#endif // ENLACETCP_H
