#include "Comms/ProtocoloMAVLink.h"

#include <cstring>

#include "Comms/CrcExtraMAVLink.h"

ProtocoloMAVLink::ProtocoloMAVLink(QObject *parent)
    : QObject(parent)
{
}

void ProtocoloMAVLink::procesarBytes(EnlaceInterfaz *enlace, const QByteArray &datos)
{
    if (datos.isEmpty()) {
        return;
    }
    _bufferEntrada.append(datos);

    const int minimoTrama = 8; // cabecera mínima sin carga
    while (_bufferEntrada.size() >= minimoTrama) {
        const quint8 inicio = static_cast<quint8>(_bufferEntrada.at(0));

        // Buscar el delimitador de trama (0xFD para v2, 0xFE para v1).
        if (inicio != 0xFD && inicio != 0xFE) {
            // Descartar el byte hasta encontrar el inicio de trama.
            _bufferEntrada.remove(0, 1);
            ++_mensajesDescartados;
            continue;
        }

        if (_bufferEntrada.size() < 2) {
            break;
        }
        const quint8 longitudCarga = static_cast<quint8>(_bufferEntrada.at(1));

        // Tamaño total: cabecera (10 v2 / 6 v1) + carga + checksum (2).
        const int tamanoCabecera = (inicio == 0xFD) ? 10 : 6;
        const int tamanoTrama = tamanoCabecera + longitudCarga + 2;
        if (_bufferEntrada.size() < tamanoTrama) {
            break; // esperando más bytes
        }

        QByteArray marco = _bufferEntrada.left(tamanoTrama);

        const bool esV2 = (inicio == 0xFD);

        // En v2 el id de mensaje ocupa 3 bytes y la cabecera incluye sistema
        // y componente en las posiciones 5 y 6. En v1 la cabecera es de
        // 6 bytes: STX LEN SEQ SYS COMP MSG.
        const quint32 idMensaje =
            esV2
                ? (static_cast<quint32>(static_cast<quint8>(marco.at(7))) |
                   (static_cast<quint32>(static_cast<quint8>(marco.at(8))) << 8) |
                   (static_cast<quint32>(static_cast<quint8>(marco.at(9))) << 16))
                : static_cast<quint32>(static_cast<quint8>(marco.at(5)));

        const quint8 idSistema    = static_cast<quint8>(marco.at(esV2 ? 5 : 3));
        const quint8 idComponente = static_cast<quint8>(marco.at(esV2 ? 6 : 4));

        // Validar checksum.
        const quint16 checksumCalculado =
            calcularChecksum(marco, longitudCarga, idMensaje, tamanoCabecera);
        const quint16 checksumRecibido =
            static_cast<quint16>(static_cast<quint8>(marco.at(tamanoTrama - 2)) |
                                 (static_cast<quint16>(static_cast<quint8>(marco.at(tamanoTrama - 1))) << 8));

        if (checksumCalculado != checksumRecibido) {
            _bufferEntrada.remove(0, 1);
            ++_mensajesDescartados;
            continue;
        }

        MensajeMAVLink mensaje;
        mensaje.version = esV2 ? 2 : 1;
        mensaje.idSistema = idSistema;
        mensaje.idComponente = idComponente;
        mensaje.idMensaje = idMensaje;
        mensaje.carga = marco.mid(tamanoCabecera, longitudCarga);
        mensaje.marco = marco;
        mensaje.horaRecepcion = QDateTime::currentDateTimeUtc();
        mensaje.enlace = enlace;

        ++_mensajesDecodificados;
        _bufferEntrada.remove(0, tamanoTrama);
        emit contadorActualizado();
        _despachar(mensaje);
    }
}

quint16 ProtocoloMAVLink::calcularChecksum(const QByteArray &marco,
                                           quint8 longitudCarga,
                                           quint8 idMensaje,
                                           int tamanoCabecera)
{
    // Algoritmo X.25 usado por MAVLink.
    quint16 crc = 0xFFFF;
    const auto actualizar = [&crc](quint8 dato) {
        quint8 tmp = dato ^ static_cast<quint8>(crc & 0xFF);
        tmp ^= (tmp << 4) & 0xFF;
        crc = static_cast<quint16>((crc >> 8) ^ (tmp << 8) ^ (tmp << 3) ^ (tmp >> 4));
    };

    // Se recorre la cabecera (incluido el id de mensaje) y la carga.
    for (int i = 0; i < tamanoCabecera + longitudCarga; ++i) {
        actualizar(static_cast<quint8>(marco.at(i)));
    }
    // Semilla específica del mensaje (crc_extra).
    actualizar(CrcExtraMAVLink::crcExtra(idMensaje));
    return crc;
}

void ProtocoloMAVLink::_despachar(const MensajeMAVLink &mensaje)
{
    emit mensajeRecibido(mensaje);

    switch (mensaje.idMensaje) {
    case MensajeMAV::CORAZON:
        emit latidoRecibido(mensaje);
        break;
    case MensajeMAV::POSICION_GLOBAL_INT:
        emit posicionRecibida(mensaje);
        break;
    case MensajeMAV::ACTITUD:
        emit actitudRecibida(mensaje);
        break;
    case MensajeMAV::SYS_STATUS:
        emit estadoRecibido(mensaje);
        break;
    default:
        break;
    }
}

// --- Lectura de campos en formato little-endian MAVLink -------------------
float ProtocoloMAVLink::leerFlotante(const QByteArray &carga, int desplazamiento)
{
    if (desplazamiento < 0 || desplazamiento + 4 > carga.size()) {
        return 0.0f;
    }
    quint32 valor = static_cast<quint32>(static_cast<quint8>(carga.at(desplazamiento))) |
                    (static_cast<quint32>(static_cast<quint8>(carga.at(desplazamiento + 1))) << 8) |
                    (static_cast<quint32>(static_cast<quint8>(carga.at(desplazamiento + 2))) << 16) |
                    (static_cast<quint32>(static_cast<quint8>(carga.at(desplazamiento + 3))) << 24);
    float resultado;
    std::memcpy(&resultado, &valor, sizeof(resultado));
    return resultado;
}

quint32 ProtocoloMAVLink::leerEntero(const QByteArray &carga, int desplazamiento)
{
    if (desplazamiento < 0 || desplazamiento + 4 > carga.size()) {
        return 0;
    }
    return static_cast<quint32>(static_cast<quint8>(carga.at(desplazamiento))) |
           (static_cast<quint32>(static_cast<quint8>(carga.at(desplazamiento + 1))) << 8) |
           (static_cast<quint32>(static_cast<quint8>(carga.at(desplazamiento + 2))) << 16) |
           (static_cast<quint32>(static_cast<quint8>(carga.at(desplazamiento + 3))) << 24);
}

qint32 ProtocoloMAVLink::leerEnteroConSigno(const QByteArray &carga, int desplazamiento)
{
    return static_cast<qint32>(leerEntero(carga, desplazamiento));
}

quint16 ProtocoloMAVLink::leerCorto(const QByteArray &carga, int desplazamiento)
{
    if (desplazamiento < 0 || desplazamiento + 2 > carga.size()) {
        return 0;
    }
    return static_cast<quint16>(static_cast<quint8>(carga.at(desplazamiento))) |
           (static_cast<quint16>(static_cast<quint8>(carga.at(desplazamiento + 1))) << 8);
}

quint8 ProtocoloMAVLink::leerByte(const QByteArray &carga, int desplazamiento)
{
    if (desplazamiento < 0 || desplazamiento >= carga.size()) {
        return 0;
    }
    return static_cast<quint8>(carga.at(desplazamiento));
}

