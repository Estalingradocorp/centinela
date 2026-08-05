// ============================================================================
//  ProveedorTeselas: descarga y cachea teselas de mapas de proveedores abiertos.
//
//  Usa servidores de teselas de código abierto (OpenStreetMap y ortoimagen
//  ESRI World Imagery) que no dependen del servicio en línea de Qt, que a
//  menudo está deshabilitado. Con una cabecera "User-Agent" adecuada para
//  cumplir la política de uso de los servidores.
// ============================================================================

#ifndef PROVEEDORTESELAS_H
#define PROVEEDORTESELAS_H

#include <QObject>
#include <QHash>
#include <QSet>
#include <QImage>
#include <QNetworkAccessManager>
#include <QUrl>

class ProveedorTeselas : public QObject
{
    Q_OBJECT

public:
    explicit ProveedorTeselas(QObject *parent = nullptr);

    /// Identificador de la tesela (clave de caché y de reenvío), por ejemplo
    /// "1/15/1234/5678" (proveedor/z/x/y).
    Q_INVOKABLE QString idTesela(int proveedor, int z, int x, int y) const;

    /// URL del servidor para una tesela, según el proveedor cartográfico.
    Q_INVOKABLE QString urlTesela(int proveedor, int z, int x, int y) const;

    /// Devuelve la imagen en caché para una clave, o nulo si aún no está lista.
    QImage imagenCache(const QString &clave) const { return _cache.value(clave); }

    /// Solicita la descarga de una tesela (si no está en caché).
    void solicitar(const QString &clave);

    /// Nombre del proveedor de teselas para User-Agent.
    Q_INVOKABLE QString servidorActual(int proveedor) const;

    Q_SIGNAL void cacheCargada(const QString &clave);

private:
    void _descargar(const QString &clave, int proveedor, int z, int x, int y);
    static int _codigoProveedor(int proveedor);

    QNetworkAccessManager _gestorRed;
    QHash<QString, QImage> _cache;
    QSet<QString> _solicitadas;
};

#endif // PROVEEDORTESELAS_H