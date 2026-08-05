// ============================================================================
//  ProtocoloMAVLink: análisis y despacho de mensajes MAVLink.
//
//  Implementación ligera y autocontenida del protocolo MAVLink v2 (con
//  retrocompatibilidad de trama v1). Recibe el flujo de bytes de los enlaces,
//  sincroniza tramas, valida el checksum y despacha cada mensaje a los
//  suscriptores mediante señales tipadas.
//
//  Mantener este módulo aislado permite reemplazar o ampliar el conjunto de
//  mensajes soportados sin tocar los enlaces ni los vehículos.
// ============================================================================

#ifndef PROTOCOLOMAVLINK_H
#define PROTOCOLOMAVLINK_H

#include <QObject>
#include <QByteArray>
#include <QVector>
#include <QDateTime>
#include <QMetaType>

#include "Comms/EnlaceInterfaz.h"

// --- Identificadores de mensaje MAVLink (subconjunto soportado) -----------
namespace MensajeMAV {
    constexpr int CORAZON   = 0;    // HEARTBEAT
    constexpr int SYS_STATUS = 1;   // SYS_STATUS
    constexpr int SYS_TIME   = 2;   // SYSTEM_TIME
    constexpr int ACTITUD    = 30;  // ATTITUDE
    constexpr int POSICION_GLOBAL_INT = 33; // GLOBAL_POSITION_INT
    constexpr int GPS_CRUDO_INT       = 24; // GPS_RAW_INT
    constexpr int ESTADO_BATERIA      = 147; // BATTERY_STATUS
    constexpr int PARAMETRO_VALOR     = 22;  // PARAM_VALUE
    constexpr int PARAMETRO_LISTA     = 21;  // PARAM_REQUEST_LIST
    constexpr int PARAMETRO_ESCRIBIR  = 23;  // PARAM_SET
    constexpr int ITEM_MISION         = 39;  // MISSION_ITEM_INT
    constexpr int CONTEO_MISION       = 44;  // MISSION_COUNT
    constexpr int LISTA_MISION        = 43;  // MISSION_REQUEST_LIST
    constexpr int SOLICITUD_MISION    = 40;  // MISSION_REQUEST_INT
    constexpr int ACK_MISION          = 47;  // MISSION_ACK
    constexpr int COMMAND_LONG        = 76;  // COMMAND_LONG
    constexpr int ACK_COMANDO         = 77;  // COMMAND_ACK
    constexpr int MODO_ESTANDAR       = 81;  // SET_MODE
    constexpr int CAMBIO_ESTADO       = 253; // STATUSTEXT
}

// --- Estructura de un mensaje MAVLink decodificado ------------------------
struct MensajeMAVLink {
    quint32  idMensaje   = 0;
    quint8   idSistema   = 0;
    quint8   idComponente = 0;
    quint8   version     = 2;
    QByteArray carga;                 // bytes de carga útil
    QByteArray marco;                 // trama completa (para reenvío)
    QDateTime horaRecepcion;
    EnlaceInterfaz *enlace = nullptr;
};

Q_DECLARE_METATYPE(MensajeMAVLink)

class ProtocoloMAVLink : public QObject
{
    Q_OBJECT

    Q_PROPERTY(quint64 mensajesDecodificadosProp READ mensajesDecodificados NOTIFY contadorActualizado)

public:
    explicit ProtocoloMAVLink(QObject *parent = nullptr);

    /// Procesa un bloque de bytes proveniente de un enlace.
    void procesarBytes(EnlaceInterfaz *enlace, const QByteArray &datos);

    /// Cantidad de mensajes válidos decodificados desde el arranque.
    Q_INVOKABLE quint64 mensajesDecodificados() const { return _mensajesDecodificados; }

    // --- Señales por mensaje importante -----------------------------------
    Q_SIGNAL void latidoRecibido(MensajeMAVLink mensaje);
    Q_SIGNAL void posicionRecibida(MensajeMAVLink mensaje);
    Q_SIGNAL void actitudRecibida(MensajeMAVLink mensaje);
    Q_SIGNAL void estadoRecibido(MensajeMAVLink mensaje);
    Q_SIGNAL void mensajeRecibido(MensajeMAVLink mensaje);
    Q_SIGNAL void contadorActualizado();

    /// Parámetros de decodificación estándar (valores 32 bits flotantes).
    static float leerFlotante(const QByteArray &carga, int desplazamiento);
    static quint32 leerEntero(const QByteArray &carga, int desplazamiento);
    static qint32 leerEnteroConSigno(const QByteArray &carga, int desplazamiento);
    static quint16 leerCorto(const QByteArray &carga, int desplazamiento);
    static quint8  leerByte(const QByteArray &carga, int desplazamiento);

    /// Calcula el checksum X.25 de una trama MAVLink (público para
    /// reutilización al construir tramas de salida).
    static quint16 calcularChecksum(const QByteArray &marco,
                                    quint8 longitudCarga,
                                    quint8 idMensaje,
                                    int tamanoCabecera);

private:
    /// Emite la señal genérica y las tipadas según el id del mensaje.
    void _despachar(const MensajeMAVLink &mensaje);

    QByteArray _bufferEntrada;
    quint64    _mensajesDecodificados = 0;
    quint64    _mensajesDescartados = 0;
};

#endif // PROTOCOLOMAVLINK_H
