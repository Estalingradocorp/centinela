// ============================================================================
//  GestorMapaEstalingrado: gestión centralizada de mapas y teselas.
//
//  Aísla la configuración del proveedor cartográfico (Ortofoto, Calles,
//  Híbrido), el modo sin conexión y la caché de teselas. Las vistas de mapa
//  consultan este gestor en lugar de depender de un proveedor concreto, lo
//  que facilita añadir nuevos proveedores en el futuro.
// ============================================================================

#ifndef GESTORMAPAESTALINGRADO_H
#define GESTORMAPAESTALINGRADO_H

#include <QObject>
#include <QGeoCoordinate>

class GestorMapaEstalingrado : public QObject
{
    Q_OBJECT

public:
    enum ProveedorMapa {
        Ortofoto,
        Calles,
        Hibrido
    };
    Q_ENUM(ProveedorMapa)

    Q_PROPERTY(ProveedorMapa proveedor READ proveedor NOTIFY proveedorCambiado)
    Q_PROPERTY(bool modoSinConexion READ modoSinConexion NOTIFY modoSinConexionCambiado)
    Q_PROPERTY(QString carpetaCache READ carpetaCache CONSTANT)
    Q_PROPERTY(QGeoCoordinate posicionInicioProp READ posicionInicio NOTIFY posicionInicioCambiada)

    explicit GestorMapaEstalingrado(QObject *parent = nullptr);

    /// Proveedor cartográfico activo.
    ProveedorMapa proveedor() const { return _proveedor; }
    Q_INVOKABLE void setProveedor(ProveedorMapa proveedor);

    /// Modo sin conexión (usa únicamente la caché de teselas).
    bool modoSinConexion() const { return _modoSinConexion; }
    Q_INVOKABLE void setModoSinConexion(bool activo);

    /// Carpeta de caché de teselas.
    QString carpetaCache() const { return _carpetaCache; }

    /// Permite sobrescribir el proveedor predeterminado de QtLocation
    /// (actualmente "osm"). Documentado como punto de extensión para añadir
    /// proveedores propietarios.
    Q_INVOKABLE QString proveedorPlugin() const { return _proveedorPlugin; }

    /// Posición de inicio por defecto (casa) mostrada al abrir el mapa.
    QGeoCoordinate posicionInicio() const { return _posicionInicio; }
    Q_INVOKABLE void setPosicionInicio(const QGeoCoordinate &posicion);

    /// Indica si hay conexión a internet disponible (para el mapa en línea).
    /// Si no la hay, las vistas usan el mapa sin conexión.
    Q_INVOKABLE bool hayInternet() const;

    /// Guarda y restaura la configuración mediante QSettings.
    void guardarConfiguracion();
    void cargarConfiguracion();

    Q_SIGNAL void proveedorCambiado();
    Q_SIGNAL void modoSinConexionCambiado();
    Q_SIGNAL void posicionInicioCambiada();

private:
    ProveedorMapa   _proveedor = Calles;
    bool            _modoSinConexion = false;
    QString         _carpetaCache;
    QString         _proveedorPlugin = QStringLiteral("osm");
    QGeoCoordinate  _posicionInicio;
};

#endif // GESTORMAPAESTALINGRADO_H
