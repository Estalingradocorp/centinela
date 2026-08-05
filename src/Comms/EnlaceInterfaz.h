// ============================================================================
//  EnlaceInterfaz: abstracción de un enlace de comunicación con un vehículo.
//
//  Sigue el patrón de capas de abstracción: los enlaces concretos (serial,
//  UDP, TCP, simulado) implementan esta interfaz, de modo que el protocolo y
//  los vehículos no dependen del transporte físico. Añadir un nuevo tipo de
//  enlace equivale a crear una subclase.
// ============================================================================

#ifndef ENLACEINTERFAZ_H
#define ENLACEINTERFAZ_H

#include <QObject>
#include <QByteArray>
#include <QDateTime>

class GestorEnlaces;

class EnlaceInterfaz : public QObject
{
    Q_OBJECT

public:
    enum TipoEnlace {
        Serial,
        Red,
        Simulado
    };
    Q_ENUM(TipoEnlace)

    explicit EnlaceInterfaz(GestorEnlaces *gestor, QObject *parent = nullptr);

    /// Nombre para mostrar del enlace.
    virtual QString nombre() const = 0;

    /// Tipo físico del enlace.
    virtual TipoEnlace tipoEnlace() const = 0;

    /// Indica si el enlace está conectado y operativo.
    virtual bool estaConectado() const = 0;

    /// Establece la conexión con el vehículo.
    virtual bool conectar() = 0;

    /// Cierra la conexión.
    virtual void desconectar() = 0;

    /// Envía un bloque de bytes por el enlace.
    virtual qint64 escribir(const QByteArray &datos) = 0;

    /// Gestor propietario de este enlace.
    GestorEnlaces *gestor() const { return _gestor; }

    /// Última vez que se recibieron datos.
    QDateTime ultimoMensajeRecibido() const { return _ultimoMensajeRecibido; }

    /// Estadísticas simples de tráfico.
    qint64 totalBytesRecibidos() const { return _bytesRecibidos; }
    qint64 totalBytesEnviados() const { return _bytesEnviados; }

    Q_SIGNAL void conectado();
    Q_SIGNAL void desconectado();
    Q_SIGNAL void errorOcurrido(const QString &descripcion);

    /// Se emite con cada bloque de bytes recibido del transporte.
    Q_SIGNAL void bytesRecibidos(const QByteArray &datos);

    /// Se emite con cada bloque de bytes enviado.
    Q_SIGNAL void bytesEnviados(const QByteArray &datos);

protected:
    void marcarRecepcion(qint64 cantidad);
    void marcarEnvio(qint64 cantidad);

    GestorEnlaces *_gestor = nullptr;
    QDateTime      _ultimoMensajeRecibido;
    qint64         _bytesRecibidos = 0;
    qint64         _bytesEnviados = 0;
};

#endif // ENLACEINTERFAZ_H
