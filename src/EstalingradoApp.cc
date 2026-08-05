#include "EstalingradoApp.h"

#include <QDebug>
#include <QFileInfo>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickStyle>

#include "Comms/GestorEnlaces.h"
#include "EstalingradoPalette.h"
#include "FactSystem/GestorParametros.h"
#include "FirmwarePlugin/FabricaPluginFirmware.h"
#include "Mapa/GestorMapaEstalingrado.h"
#include "Mapa/ProveedorImagenesTeselas.h"
#include "Mapa/ProveedorTeselas.h"
#include "MissionManager/ArbolComandosMision.h"
#include "MissionManager/GestorMision.h"
#include "MissionManager/ItemMision.h"
#include "ScreenTools.h"
#include "Vehicle/GestorMultiVehiculo.h"
#include "Vehicle/Vehiculo.h"

static EstalingradoApp *_instanciaGlobal = nullptr;

EstalingradoApp *EstalingradoApp::instancia()
{
    return _instanciaGlobal;
}

EstalingradoApp::EstalingradoApp(int &argc, char **argv)
    : QGuiApplication(argc, argv)
    , _codigoIdioma(QStringLiteral("es"))
{
    _instanciaGlobal = this;
    setApplicationDisplayName(QStringLiteral(ESTALINGRADO_NOMBRE_APP));
}

bool EstalingradoApp::inicializar()
{
    // Se utiliza el estilo base "Basic" de Qt Quick Controls; toda la
    // apariencia se define con los componentes propios de Estalingrado.
    QQuickStyle::setStyle(QStringLiteral("Basic"));

    _cargarTraducciones();
    _crearServicios();
    _cargarInterfaz();

    qInfo().noquote() << QStringLiteral("====");
    qInfo().noquote() << QStringLiteral("%1 v%2").arg(ESTALINGRADO_NOMBRE_APP, ESTALINGRADO_VERSION);
    qInfo().noquote() << QStringLiteral("  %1").arg(ESTALINGRADO_SLOGAN);
    qInfo().noquote() << QStringLiteral("====");

    return _motorQml != nullptr;
}

void EstalingradoApp::_cargarTraducciones()
{
    // Por defecto la aplicación opera en español. Este mecanismo permite
    // incorporar nuevos idiomas sin tocar la interfaz: basta con agregar
    // el archivo .qm correspondiente.
    _traductor = new QTranslator(this);
    if (_traductor->load(QStringLiteral(":/traducciones/estalingrado_es"))) {
        installTranslator(_traductor);
    }
}

void EstalingradoApp::_crearServicios()
{
    // Orden de creación importante: los gestores inferiores (enlaces) se
    // crean antes que los superiores (vehículos) porque estos los consumen.
    _gestorEnlaces   = new GestorEnlaces(this);
    _gestorMapa      = new GestorMapaEstalingrado(this);
    _proveedorTeselas = new ProveedorTeselas(this);
    _fabricaFirmware = new FabricaPluginFirmware(this);
    _gestorVehiculos = new GestorMultiVehiculo(_gestorEnlaces, this);
    _palette         = new EstalingradoPalette(this);

    registrarTiposQml();

    // La fábrica de firmware debe conocer los vehículos para asociarlos.
    _fabricaFirmware->establecerGestorVehiculos(_gestorVehiculos);
}

void EstalingradoApp::_cargarInterfaz()
{
    _motorQml = new QQmlApplicationEngine(this);
    _motorQml->rootContext()->setContextProperty(QStringLiteral("estalingradoApp"), this);

    // Expone el tema, utilidades de pantalla y servicios a las vistas.
    _motorQml->rootContext()->setContextProperty(QStringLiteral("paletteEstalingrado"), _palette);
    _motorQml->rootContext()->setContextProperty(QStringLiteral("screenTools"),
                                                 new ScreenTools(_motorQml));
    _motorQml->rootContext()->setContextProperty(QStringLiteral("gestorEnlaces"), _gestorEnlaces);
    _motorQml->rootContext()->setContextProperty(QStringLiteral("gestorVehiculos"), _gestorVehiculos);
    _motorQml->rootContext()->setContextProperty(QStringLiteral("gestorMapa"), _gestorMapa);
    _motorQml->rootContext()->setContextProperty(QStringLiteral("proveedorTeselas"),
                                                 _proveedorTeselas);

    // Proveedor de imágenes de teselas: "image://centinela/<proveedor>/<z>/<x>/<y>".
    _motorQml->addImageProvider(QStringLiteral("centinela"),
                                new ProveedorImagenesTeselas(_proveedorTeselas));

    const QUrl url(QStringLiteral("qrc:/qml/principal/VentanaPrincipal.qml"));
    QObject::connect(_motorQml, &QQmlApplicationEngine::objectCreated,
                     this, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl) {
            qFatal("No se pudo cargar la interfaz principal: %s", qPrintable(url.toString()));
        }
    }, Qt::DirectConnection);

    _motorQml->load(url);
}

QString EstalingradoApp::idiomaActivo() const
{
    return _codigoIdioma;
}

void EstalingradoApp::registrarTiposQml()
{
    // Registro de tipos expuestos a QML. La jerarquía se mantiene simple:
    // cada clase registrada es directamente consumible por las vistas.
    qmlRegisterType<EstalingradoPalette>("Estalingrado.Core", 1, 0, "PaletaEstalingrado");
    qmlRegisterType<ScreenTools>("Estalingrado.Core", 1, 0, "ScreenTools");

    qmlRegisterType<GestorMapaEstalingrado>("Estalingrado.Mapa", 1, 0, "GestorMapa");

    qmlRegisterUncreatableType<Vehiculo>("Estalingrado.Vehiculo", 1, 0, "Vehiculo",
        QStringLiteral("Los vehículos son creados por GestorMultiVehiculo"));
    qmlRegisterType<GestorMultiVehiculo>("Estalingrado.Vehiculo", 1, 0, "GestorMultiVehiculo");

    qmlRegisterType<GestorMision>("Estalingrado.Mision", 1, 0, "GestorMision");
    qmlRegisterUncreatableType<ItemMision>("Estalingrado.Mision", 1, 0, "ItemMision",
        QStringLiteral("Los elementos de misión se crean mediante el GestorMision"));
    qmlRegisterType<ArbolComandosMision>("Estalingrado.Mision", 1, 0, "ArbolComandosMision");
}
