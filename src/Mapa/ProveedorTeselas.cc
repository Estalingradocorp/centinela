#include "Mapa/ProveedorTeselas.h"

#include <QDebug>
#include <QNetworkReply>
#include <QNetworkRequest>

namespace {
// Proveedor cartográfico (coincide con GestorMapaEstalingrado::ProveedorMapa).
constexpr int PROVEEDOR_CALLES  = 1;   // OpenStreetMap (mapa de calles)
constexpr int PROVEEDOR_ORTOFOTO = 0;  // ESRI World Imagery (ortofoto)
constexpr int PROVEEDOR_HIBRIDO = 2;   // Ortofoto (reserva)

QString claveDe(const QString &id)
{
    return id;
}
} // namespace

ProveedorTeselas::ProveedorTeselas(QObject *parent)
    : QObject(parent)
{
}

QString ProveedorTeselas::idTesela(int proveedor, int z, int x, int y) const
{
    return QStringLiteral("%1/%2/%3/%4").arg(proveedor).arg(z).arg(x).arg(y);
}

QString ProveedorTeselas::urlTesela(int proveedor, int z, int x, int y) const
{
    switch (_codigoProveedor(proveedor)) {
    case PROVEEDOR_ORTOFOTO:
    case PROVEEDOR_HIBRIDO:
        // Ortoimagen ESRI (mundo). Formato /{z}/{y}/{x}.
        return QStringLiteral(
                   "https://server.arcgisonline.com/ArcGIS/rest/services/"
                   "World_Imagery/MapServer/tile/%1/%2/%3")
            .arg(z).arg(y).arg(x);
    case PROVEEDOR_CALLES:
    default:
        // OpenStreetMap (calles). Formato /{z}/{x}/{y}.
        return QStringLiteral("https://tile.openstreetmap.org/%1/%2/%3.png")
            .arg(z).arg(x).arg(y);
    }
}

QString ProveedorTeselas::servidorActual(int proveedor) const
{
    switch (_codigoProveedor(proveedor)) {
    case PROVEEDOR_ORTOFOTO:
    case PROVEEDOR_HIBRIDO:
        return QStringLiteral("ESRI World Imagery");
    case PROVEEDOR_CALLES:
    default:
        return QStringLiteral("OpenStreetMap");
    }
}

void ProveedorTeselas::solicitar(const QString &clave)
{
    if (_cache.contains(clave) || _solicitadas.contains(clave)) {
        return;
    }

    const QStringList partes = clave.split(QLatin1Char('/'));
    if (partes.size() != 4) {
        return;
    }
    bool okP = false, okZ = false, okX = false, okY = false;
    const int p = partes.at(0).toInt(&okP);
    const int z = partes.at(1).toInt(&okZ);
    const int x = partes.at(2).toInt(&okX);
    const int y = partes.at(3).toInt(&okY);
    if (!okP || !okZ || !okX || !okY) {
        return;
    }

    _solicitadas.insert(clave);
    _descargar(clave, p, z, x, y);
}

void ProveedorTeselas::_descargar(const QString &clave, int proveedor, int z, int x, int y)
{
    QNetworkRequest solicitud(QUrl(urlTesela(proveedor, z, x, y)));
    solicitud.setHeader(QNetworkRequest::UserAgentHeader,
                        QStringLiteral("Centinela/1.0 (estacion-de-control; uso ligero)"));
    solicitud.setAttribute(QNetworkRequest::Http2AllowedAttribute, false);

    QNetworkReply *respuesta = _gestorRed.get(solicitud);
    QObject::connect(respuesta, &QNetworkReply::finished, this, [this, respuesta, clave]() {
        respuesta->deleteLater();
        if (respuesta->error() != QNetworkReply::NoError) {
            _solicitadas.remove(clave);
            return;
        }
        QImage imagen;
        if (!imagen.loadFromData(respuesta->readAll())) {
            _solicitadas.remove(clave);
            return;
        }
        _cache.insert(clave, imagen);
        _solicitadas.remove(clave);
        emit cacheCargada(clave);
    });
}

int ProveedorTeselas::_codigoProveedor(int proveedor)
{
    return proveedor;
}
