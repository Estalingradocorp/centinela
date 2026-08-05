// ============================================================================
//  GestorEnlaces: fachada de la capa de comunicaciones.
//
//  Es responsable del ciclo de vida de todos los enlaces del sistema.
//  Reúne el patrón Facade de QGC: las vistas y los vehículos nunca acceden
//  directamente a un enlace concreto; solicitan servicios al gestor.
// ============================================================================

#ifndef GESTORENLACES_H
#define GESTORENLACES_H

#include <QObject>
#include <QList>

#include "Comms/EnlaceInterfaz.h"
#include "Comms/ProtocoloMAVLink.h"

class EnlaceSimulado;

class GestorEnlaces : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int cantidadEnlacesProp READ cantidadEnlaces NOTIFY estadoEnlacesCambiado)
    Q_PROPERTY(int cantidadEnlacesConectadosProp READ cantidadEnlacesConectados NOTIFY estadoEnlacesCambiado)

public:
    explicit GestorEnlaces(QObject *parent = nullptr);
    ~GestorEnlaces() override;

    /// Registra un nuevo enlace. El gestor se convierte en propietario.
    void agregarEnlace(EnlaceInterfaz *enlace);

    /// Devuelve la lista de enlaces activos.
    QList<EnlaceInterfaz*> enlaces() const { return _enlaces; }

    /// Enlaces conectados.
    QList<EnlaceInterfaz*> enlacesConectados() const;

    /// Desconecta y elimina un enlace.
    void eliminarEnlace(EnlaceInterfaz *enlace);

    /// Protocolo que procesa el flujo de bytes de todos los enlaces.
    Q_INVOKABLE ProtocoloMAVLink *protocolo() const { return _protocolo; }

    /// Número de enlaces activos (para la interfaz).
    Q_INVOKABLE int cantidadEnlaces() const { return _enlaces.size(); }
    Q_INVOKABLE int cantidadEnlacesConectados() const;

    /// Crea y conecta un enlace simulado de demostración.
    Q_INVOKABLE void conectarSimulacion();

    /// Crea y conecta un enlace simulado con el id de sistema indicado.
    Q_INVOKABLE void conectarSimulacionConId(quint8 idSistema);

    /// Desconecta el enlace simulado de demostración.
    Q_INVOKABLE void desconectarSimulacion();

    /// Inicia el vuelo de la simulación.
    Q_INVOKABLE void iniciarVueloSimulado();

    Q_SIGNAL void enlaceAgregado(EnlaceInterfaz *enlace);
    Q_SIGNAL void enlaceEliminado(EnlaceInterfaz *enlace);
    Q_SIGNAL void estadoEnlacesCambiado();

private:
    void _conectarEnlace(EnlaceInterfaz *enlace);

    QList<EnlaceInterfaz*> _enlaces;
    ProtocoloMAVLink      *_protocolo = nullptr;
    EnlaceSimulado        *_enlaceSimulado = nullptr;
};

#endif // GESTORENLACES_H
