#include "Comms/GestorEnlaces.h"

#include <QDebug>

#include "Comms/EnlaceSimulado.h"
#include "Comms/ProtocoloMAVLink.h"

GestorEnlaces::GestorEnlaces(QObject *parent)
    : QObject(parent)
    , _protocolo(new ProtocoloMAVLink(this))
{
}

GestorEnlaces::~GestorEnlaces()
{
    for (EnlaceInterfaz *enlace : _enlaces) {
        enlace->desconectar();
    }
}

void GestorEnlaces::agregarEnlace(EnlaceInterfaz *enlace)
{
    if (!enlace || _enlaces.contains(enlace)) {
        return;
    }

    _enlaces.append(enlace);
    enlace->setParent(this);
    _conectarEnlace(enlace);

    // Todo el tráfico entrante se canaliza al protocolo de mensajes.
    // Se captura el enlace para que el protocolo conozca su origen.
    QObject::connect(enlace, &EnlaceInterfaz::bytesRecibidos, this,
                     [this, enlace](const QByteArray &datos) {
        _protocolo->procesarBytes(enlace, datos);
    });

    emit enlaceAgregado(enlace);
    emit estadoEnlacesCambiado();
}

QList<EnlaceInterfaz*> GestorEnlaces::enlacesConectados() const
{
    QList<EnlaceInterfaz*> resultado;
    for (EnlaceInterfaz *enlace : _enlaces) {
        if (enlace->estaConectado()) {
            resultado.append(enlace);
        }
    }
    return resultado;
}

int GestorEnlaces::cantidadEnlacesConectados() const
{
    return enlacesConectados().size();
}

void GestorEnlaces::eliminarEnlace(EnlaceInterfaz *enlace)
{
    if (!enlace) {
        return;
    }
    enlace->desconectar();
    _enlaces.removeAll(enlace);
    enlace->deleteLater();
    emit enlaceEliminado(enlace);
    emit estadoEnlacesCambiado();
}

void GestorEnlaces::conectarSimulacion()
{
    conectarSimulacionConId(1);
}

void GestorEnlaces::conectarSimulacionConId(quint8 idSistema)
{
    if (_enlaceSimulado && _enlaceSimulado->estaConectado()) {
        return;
    }
    _enlaceSimulado = new EnlaceSimulado(this, idSistema);
    agregarEnlace(_enlaceSimulado);
    _enlaceSimulado->conectar();
    qInfo().noquote() << QStringLiteral("Simulación conectada (sistema %1)").arg(idSistema);
}

void GestorEnlaces::desconectarSimulacion()
{
    if (_enlaceSimulado) {
        eliminarEnlace(_enlaceSimulado);
        _enlaceSimulado = nullptr;
    }
}

void GestorEnlaces::iniciarVueloSimulado()
{
    if (_enlaceSimulado) {
        _enlaceSimulado->iniciarVuelo();
    }
}

void GestorEnlaces::_conectarEnlace(EnlaceInterfaz *enlace)
{
    QObject::connect(enlace, &EnlaceInterfaz::conectado, this, [this, enlace]() {
        emit estadoEnlacesCambiado();
    });
    QObject::connect(enlace, &EnlaceInterfaz::desconectado, this, [this, enlace]() {
        emit estadoEnlacesCambiado();
    });
    QObject::connect(enlace, &EnlaceInterfaz::errorOcurrido, this,
                     [this](const QString &descripcion) {
        qWarning() << "[Enlace]" << descripcion;
    });
}
