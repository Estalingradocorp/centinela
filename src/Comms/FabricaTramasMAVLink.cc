#include "Comms/FabricaTramasMAVLink.h"

#include <cstring>

#include "Comms/CrcExtraMAVLink.h"
#include "Comms/ProtocoloMAVLink.h"

namespace FabricaTramasMAVLink {

void escribirFlotante(QByteArray &carga, int desplazamiento, float valor)
{
    quint32 bits;
    std::memcpy(&bits, &valor, sizeof(bits));
    escribirEntero(carga, desplazamiento, bits);
}

void escribirEntero(QByteArray &carga, int desplazamiento, quint32 valor)
{
    carga[desplazamiento]     = static_cast<char>(valor & 0xFF);
    carga[desplazamiento + 1] = static_cast<char>((valor >> 8) & 0xFF);
    carga[desplazamiento + 2] = static_cast<char>((valor >> 16) & 0xFF);
    carga[desplazamiento + 3] = static_cast<char>((valor >> 24) & 0xFF);
}

void escribirCorto(QByteArray &carga, int desplazamiento, quint16 valor)
{
    carga[desplazamiento]     = static_cast<char>(valor & 0xFF);
    carga[desplazamiento + 1] = static_cast<char>((valor >> 8) & 0xFF);
}

QByteArray construirTrama(quint8 idMensaje, quint8 idSistema, quint8 idComponente, const QByteArray &carga)
{
    // Cabecera MAVLink v2 (10 bytes) + carga + checksum (2 bytes).
    // Formato: STX LEN INC CMP SEQ SYS COMP MSG1 MSG2 MSG3 [CARGA] [CRC lo] [CRC hi]
    QByteArray trama;
    trama.resize(10 + carga.size() + 2);
    trama[0] = static_cast<char>(0xFD);          // STX v2
    trama[1] = static_cast<char>(carga.size());  // LEN
    trama[2] = static_cast<char>(0x00);          // banderas de incompatibilidad
    trama[3] = static_cast<char>(0x00);          // banderas de compatibilidad
    trama[4] = static_cast<char>(0x00);          // secuencia
    trama[5] = static_cast<char>(idSistema);
    trama[6] = static_cast<char>(idComponente);
    trama[7] = static_cast<char>(idMensaje);     // MSG1 (id de mensaje, 24 bits)
    trama[8] = static_cast<char>(0x00);          // MSG2
    trama[9] = static_cast<char>(0x00);          // MSG3

    if (!carga.isEmpty()) {
        std::memcpy(trama.data() + 10, carga.constData(), carga.size());
    }

    const quint16 crc = ProtocoloMAVLink::calcularChecksum(trama, carga.size(), idMensaje, 10);
    const int posicionCrc = trama.size() - 2;
    trama[posicionCrc]     = static_cast<char>(crc & 0xFF);
    trama[posicionCrc + 1] = static_cast<char>((crc >> 8) & 0xFF);
    return trama;
}

QByteArray corazon(quint8 idSistema, quint8 idComponente,
                   quint8 tipo, quint8 modoBase, quint8 modoPersonalizado)
{
    QByteArray carga(9, '\0');
    carga[0] = static_cast<char>(tipo);
    carga[1] = static_cast<char>(0x00); // autopiloto
    carga[2] = static_cast<char>(modoBase);
    carga[3] = static_cast<char>(modoPersonalizado);
    escribirEntero(carga, 5, 0); // firmware version
    return construirTrama(MensajeMAV::CORAZON, idSistema, idComponente, carga);
}

QByteArray posicionGlobalInt(quint8 idSistema, quint8 idComponente,
                             qint32 lat, qint32 lon, qint32 altitudRelativa, quint16 rumbo)
{
    QByteArray carga(28, '\0');
    escribirEntero(carga, 0, static_cast<quint32>(lat));
    escribirEntero(carga, 4, static_cast<quint32>(lon));
    escribirEntero(carga, 8, 0);                    // altitud absoluta
    escribirEntero(carga, 12, static_cast<quint32>(altitudRelativa));
    escribirCorto(carga, 16, 0);                    // vx
    escribirCorto(carga, 18, 0);                    // vy
    escribirCorto(carga, 20, 0);                    // vz
    escribirCorto(carga, 22, rumbo);
    return construirTrama(MensajeMAV::POSICION_GLOBAL_INT, idSistema, idComponente, carga);
}

QByteArray actitud(quint8 idSistema, quint8 idComponente,
                   float cabeceo, float alabeo, float guinada)
{
    QByteArray carga(28, '\0');
    escribirFlotante(carga, 0, cabeceo);
    escribirFlotante(carga, 4, alabeo);
    escribirFlotante(carga, 8, guinada);
    escribirFlotante(carga, 12, 0.0f); // velocidad angular x
    escribirFlotante(carga, 16, 0.0f); // velocidad angular y
    escribirFlotante(carga, 20, 0.0f); // velocidad angular z
    escribirFlotante(carga, 24, 0.0f); // tiempo de vuelo
    return construirTrama(MensajeMAV::ACTITUD, idSistema, idComponente, carga);
}

QByteArray estadoSistema(quint8 idSistema, quint8 idComponente,
                         quint16 voltaje, quint16 corriente, quint8 bateriaRestante)
{
    QByteArray carga(31, '\0');
    escribirEntero(carga, 0, 0);   // carga del procesador
    escribirCorto(carga, 4, voltaje);    // voltaje de la batería 1 (mV)
    escribirCorto(carga, 6, corriente);  // corriente (cA)
    escribirCorto(carga, 8, 0);          // voltaje batería 2
    escribirCorto(carga, 10, 0);         // corriente batería 2
    escribirEntero(carga, 16, 0);        // estado de vuelo
    carga[20] = static_cast<char>(0);    // fallos de comunicación
    carga[21] = static_cast<char>(0);    // fallos del vehículo
    carga[22] = static_cast<char>(0);    // fallos del sensor
    carga[24] = static_cast<char>(bateriaRestante); // nivel restante %
    return construirTrama(MensajeMAV::SYS_STATUS, idSistema, idComponente, carga);
}

QByteArray estadoBateria(quint8 idSistema, quint8 idComponente,
                         float voltaje, float corriente, qint8 restante)
{
    QByteArray carga(41, '\0');
    carga[0] = static_cast<char>(0);   // id de batería
    escribirEntero(carga, 4, 0);       // voltaje_celda[0]
    escribirEntero(carga, 8, 0);       // voltaje_celda[1]
    carga[24] = static_cast<char>(restante);
    carga[36] = static_cast<char>(0);  // id de batería
    escribirFlotante(carga, 28, corriente);
    escribirFlotante(carga, 32, voltaje);
    return construirTrama(MensajeMAV::ESTADO_BATERIA, idSistema, idComponente, carga);
}

QByteArray cambioEstado(quint8 idSistema, quint8 idComponente,
                        quint8 severidad, const QString &texto)
{
    const QByteArray utf8 = texto.toUtf8();
    QByteArray carga(53, '\0');
    carga[0] = static_cast<char>(severidad);
    const int cantidad = qMin(50, utf8.size());
    for (int i = 0; i < cantidad; ++i) {
        carga[1 + i] = utf8.at(i);
    }
    return construirTrama(MensajeMAV::CAMBIO_ESTADO, idSistema, idComponente, carga);
}

QByteArray contadorMision(quint8 idSistema, quint8 idComponente,
                          quint16 contador, quint8 idMision)
{
    QByteArray carga(4, '\0');
    escribirCorto(carga, 0, contador);
    carga[2] = static_cast<char>(idMision);
    return construirTrama(MensajeMAV::CONTEO_MISION, idSistema, idComponente, carga);
}

QByteArray itemMisionInt(quint8 idSistema, quint8 idComponente,
                         quint16 indice, quint16 comando, quint8 marco,
                         qint32 x, qint32 y, float z,
                         float p1, float p2, float p3, float p4,
                         quint8 actual, quint8 autocontinuo, quint8 idMision)
{
    QByteArray carga(37, '\0');
    carga[0] = static_cast<char>(marco);
    escribirCorto(carga, 1, autocontinuo);
    escribirCorto(carga, 3, comando);
    escribirCorto(carga, 5, indice);
    escribirFlotante(carga, 7, p1);
    escribirFlotante(carga, 11, p2);
    escribirFlotante(carga, 15, p3);
    escribirFlotante(carga, 19, p4);
    escribirEntero(carga, 23, static_cast<quint32>(x));
    escribirEntero(carga, 27, static_cast<quint32>(y));
    escribirFlotante(carga, 31, z);
    carga[35] = static_cast<char>(idMision);
    carga[36] = static_cast<char>(actual);
    return construirTrama(MensajeMAV::ITEM_MISION, idSistema, idComponente, carga);
}

QByteArray ackMision(quint8 idSistema, quint8 idComponente,
                     quint8 resultado, quint8 idMision)
{
    QByteArray carga(3, '\0');
    carga[0] = static_cast<char>(idMision);
    carga[1] = static_cast<char>(resultado);
    return construirTrama(MensajeMAV::ACK_MISION, idSistema, idComponente, carga);
}

QByteArray ackComando(quint8 idSistema, quint8 idComponente,
                      quint16 comando, quint8 resultado)
{
    QByteArray carga(3, '\0');
    escribirCorto(carga, 0, comando);
    carga[2] = static_cast<char>(resultado);
    return construirTrama(MensajeMAV::ACK_COMANDO, idSistema, idComponente, carga);
}

QByteArray parametroValor(quint8 idSistema, quint8 idComponente,
                          const QByteArray &idParametro,
                          float valor, quint8 tipo, quint16 contador, quint16 total)
{
    QByteArray carga(25, '\0');
    escribirFlotante(carga, 0, valor);
    carga[4] = static_cast<char>(tipo);
    const int cantidad = qMin(16, idParametro.size());
    for (int i = 0; i < cantidad; ++i) {
        carga[5 + i] = idParametro.at(i);
    }
    escribirCorto(carga, 21, contador);
    escribirCorto(carga, 23, total);
    return construirTrama(MensajeMAV::PARAMETRO_VALOR, idSistema, idComponente, carga);
}

QByteArray parametroLista(quint8 idSistema, quint8 idComponente, quint8 idMision)
{
    QByteArray carga(2, '\0');
    carga[0] = static_cast<char>(idMision);
    return construirTrama(MensajeMAV::PARAMETRO_LISTA, idSistema, idComponente, carga);
}

} // namespace FabricaTramasMAVLink
