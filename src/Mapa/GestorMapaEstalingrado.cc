#include "Mapa/GestorMapaEstalingrado.h"

#include <QDebug>
#include <QDir>
#include <QNetworkInformation>
#include <QSettings>
#include <QStandardPaths>

GestorMapaEstalingrado::GestorMapaEstalingrado(QObject *parent)
    : QObject(parent)
    , _posicionInicio(20.677, -103.347) // Guadalajara, México
{
    _carpetaCache = QStandardPaths::writableLocation(QStandardPaths::CacheLocation)
                        + QLatin1String("/teselas");
    QDir().mkpath(_carpetaCache);
    cargarConfiguracion();
}

void GestorMapaEstalingrado::setProveedor(ProveedorMapa proveedor)
{
    if (_proveedor == proveedor) {
        return;
    }
    _proveedor = proveedor;
    emit proveedorCambiado();
}

void GestorMapaEstalingrado::setModoSinConexion(bool activo)
{
    if (_modoSinConexion == activo) {
        return;
    }
    _modoSinConexion = activo;
    emit modoSinConexionCambiado();
}

void GestorMapaEstalingrado::setPosicionInicio(const QGeoCoordinate &posicion)
{
    if (!posicion.isValid()) {
        return;
    }
    _posicionInicio = posicion;
    emit posicionInicioCambiada();
}

bool GestorMapaEstalingrado::hayInternet() const
{
    // Se carga el backend de red predeterminado del sistema (en Windows,
    // el "Network List Manager"). Solo se considera que hay internet cuando
    // el sistema lo reporta como "en línea"; en cualquier otro caso se
    // prefiere el mapa sin conexión para no mostrar un mapa en blanco.
    if (!QNetworkInformation::loadDefaultBackend()) {
        return false;
    }
    const QNetworkInformation *informacion = QNetworkInformation::instance();
    return informacion
        && informacion->reachability() == QNetworkInformation::Reachability::Online;
}

void GestorMapaEstalingrado::guardarConfiguracion()
{
    QSettings ajustes;
    ajustes.setValue(QStringLiteral("mapa/proveedor"), static_cast<int>(_proveedor));
    ajustes.setValue(QStringLiteral("mapa/sinConexion"), _modoSinConexion);
    ajustes.setValue(QStringLiteral("mapa/latitudInicio"), _posicionInicio.latitude());
    ajustes.setValue(QStringLiteral("mapa/longitudInicio"), _posicionInicio.longitude());
}

void GestorMapaEstalingrado::cargarConfiguracion()
{
    QSettings ajustes;
    _proveedor = static_cast<ProveedorMapa>(
        ajustes.value(QStringLiteral("mapa/proveedor"), static_cast<int>(Calles)).toInt());
    _modoSinConexion = ajustes.value(QStringLiteral("mapa/sinConexion"), false).toBool();
    const double lat = ajustes.value(QStringLiteral("mapa/latitudInicio"), _posicionInicio.latitude()).toDouble();
    const double lon = ajustes.value(QStringLiteral("mapa/longitudInicio"), _posicionInicio.longitude()).toDouble();
    _posicionInicio = QGeoCoordinate(lat, lon);
}
