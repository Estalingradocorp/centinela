#include "Mapa/ProveedorImagenesTeselas.h"

#include <QColor>

ProveedorImagenesTeselas::ProveedorImagenesTeselas(ProveedorTeselas *gestor)
    : QQuickImageProvider(QQuickImageProvider::Image)
    , _gestor(gestor)
{
}

QImage ProveedorImagenesTeselas::requestImage(const QString &id, QSize *tamano, const QSize &tamanoSolicitado)
{
    Q_UNUSED(tamanoSolicitado);

    const QString clave = id; // formato "proveedor/z/x/y"
    if (!_gestor) {
        return QImage();
    }

    const QImage enCache = _gestor->imagenCache(clave);
    if (!enCache.isNull()) {
        if (tamano) {
            *tamano = enCache.size();
        }
        return enCache;
    }

    // No está en caché: se solicita la descarga y se devuelve un marcador
    // de carga; cuando cacheCargada() notifique, la vista recargará.
    _gestor->solicitar(clave);

    if (tamano) {
        *tamano = QSize(256, 256);
    }
    QImage cargando(256, 256, QImage::Format_ARGB32);
    cargando.fill(QColor(7, 11, 16));
    return cargando;
}
