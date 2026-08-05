// ============================================================================
//  EstalingradoApp: aplicación singleton que orquesta todos los servicios.
//
//  Es el corazón de la arquitectura: posee los gestores singleton y expone
//  el acceso global a través de la macro estalingradoApp(). Cualquier nueva
//  funcionalidad se registra aquí como un servicio más, manteniendo el resto
//  del sistema desacoplado.
// ============================================================================

#ifndef ESTALINGRADOAPP_H
#define ESTALINGRADOAPP_H

#include <QGuiApplication>
#include <QPointer>
#include <QQmlApplicationEngine>
#include <QTranslator>

#include "EstalingradoVersion.h"

class GestorEnlaces;
class GestorMultiVehiculo;
class FabricaPluginFirmware;
class GestorMapaEstalingrado;
class GestorParametros;
class EstalingradoPalette;
class ProveedorTeselas;

// Acceso global a la aplicación.
#define estalingradoApp (static_cast<EstalingradoApp*>(EstalingradoApp::instancia()))

class EstalingradoApp : public QGuiApplication
{
    Q_OBJECT

public:
    EstalingradoApp(int &argc, char **argv);

    /// Devuelve la instancia única de la aplicación.
    static EstalingradoApp *instancia();

    /// Realiza la secuencia completa de arranque del sistema.
    bool inicializar();

    // --- Getters de servicios singleton --------------------------------
    GestorEnlaces               *gestorEnlaces() const        { return _gestorEnlaces; }
    GestorMultiVehiculo         *gestorVehiculos() const      { return _gestorVehiculos; }
    FabricaPluginFirmware       *fabricaFirmware() const      { return _fabricaFirmware; }
    GestorMapaEstalingrado      *gestorMapa() const           { return _gestorMapa; }
    EstalingradoPalette         *palette() const              { return _palette; }

    /// Motor QML en uso.
    QQmlApplicationEngine *motorQml() const { return _motorQml; }

    /// Proveedor de teselas de mapas.
    ProveedorTeselas *proveedorTeselas() const { return _proveedorTeselas; }

    /// Idioma activo del sistema (código ISO, p. ej. "es").
    Q_INVOKABLE QString idiomaActivo() const;

    /// Registra los tipos C++ disponibles en QML.
    void registrarTiposQml();

    // --- Señales --------------------------------------------------------
    Q_SIGNAL void idiomaCambiado(const QString &codigoIdioma);

private:
    void _cargarTraducciones();
    void _crearServicios();
    void _cargarInterfaz();

    QQmlApplicationEngine    *_motorQml = nullptr;
    QTranslator              *_traductor = nullptr;
    QString                   _codigoIdioma;

    GestorEnlaces             *_gestorEnlaces = nullptr;
    GestorMultiVehiculo       *_gestorVehiculos = nullptr;
    FabricaPluginFirmware     *_fabricaFirmware = nullptr;
    GestorMapaEstalingrado    *_gestorMapa = nullptr;
    EstalingradoPalette       *_palette = nullptr;
    ProveedorTeselas          *_proveedorTeselas = nullptr;
};

#endif // ESTALINGRADOAPP_H
