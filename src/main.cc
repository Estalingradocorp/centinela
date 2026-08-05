// ============================================================================
//  Punto de entrada de Centinela.
//
//  Sigue el patrón de arranque de una estación de control de tierra:
//    1. Se crea la aplicación (singleton).
//    2. Se inicializan los servicios (enlaces, vehículos, parámetros, mapa).
//    3. Se carga la interfaz QML.
//    4. Se ejecuta el bucle de eventos.
// ============================================================================

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QIcon>
#include <QMessageLogContext>
#include <QTextStream>

#include "EstalingradoApp.h"
#include "EstalingradoVersion.h"

// ============================================================================
//  Registro de mensajes de Qt en un archivo de diagnóstico (estalingrado.log).
// ============================================================================

static void registrarMensajeQt(QtMsgType tipo, const QMessageLogContext &contexto, const QString &mensaje)
{
    Q_UNUSED(contexto);

    const QString nivel = [tipo]() {
        switch (tipo) {
        case QtDebugMsg:    return QStringLiteral("DEPURACIÓN");
        case QtInfoMsg:     return QStringLiteral("INFO");
        case QtWarningMsg:  return QStringLiteral("ADVERTENCIA");
        case QtCriticalMsg: return QStringLiteral("CRÍTICO");
        case QtFatalMsg:    return QStringLiteral("FATAL");
        }
        return QStringLiteral("DESCONOCIDO");
    }();

    QFile archivo(QDir::currentPath() + QLatin1String("/centinela.log"));
    if (archivo.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream flujo(&archivo);
        flujo << QDateTime::currentDateTime().toString(Qt::ISODate)
              << QLatin1Char(' ') << nivel << QLatin1Char(' ') << mensaje << QLatin1Char('\n');
    }
}

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName(QStringLiteral("Estalingrado Corp"));
    QCoreApplication::setOrganizationDomain(QStringLiteral(ESTALINGRADO_DOMINIO));
    QCoreApplication::setApplicationName(QStringLiteral("Centinela"));
    QCoreApplication::setApplicationVersion(QStringLiteral(ESTALINGRADO_VERSION));

    QGuiApplication::setAttribute(Qt::AA_DontUseNativeMenuBar, false);

    qInstallMessageHandler(registrarMensajeQt);

    EstalingradoApp app(argc, argv);

    // Icono del producto (Centinela) para la barra de tareas y ventanas.
    app.setWindowIcon(QIcon(QStringLiteral(":/imagenes/centinela_logo.svg")));

    if (!app.inicializar()) {
        return 1;
    }

    return app.exec();
}
