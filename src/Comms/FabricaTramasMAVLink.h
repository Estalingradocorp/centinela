// ============================================================================
//  FabricaTramasMAVLink: construcción de tramas MAVLink v2 de salida.
//  Útil para el enlace simulado, pruebas y envío de comandos.
// ============================================================================

#ifndef FABRICATRAMASMAVLINK_H
#define FABRICATRAMASMAVLINK_H

#include <QByteArray>

namespace FabricaTramasMAVLink {

/// Construye una trama MAVLink v2 genérica.
QByteArray construirTrama(quint8 idMensaje,
                          quint8 idSistema,
                          quint8 idComponente,
                          const QByteArray &carga);

/// Mensajes de telemetría.
QByteArray corazon(quint8 idSistema, quint8 idComponente,
                   quint8 tipo = 2 /*CUADRICÓPTERO*/, quint8 modoBase = 0,
                   quint8 modoPersonalizado = 0);
QByteArray posicionGlobalInt(quint8 idSistema, quint8 idComponente,
                             qint32 lat, qint32 lon, qint32 altitudRelativa,
                             quint16 rumbo);
QByteArray actitud(quint8 idSistema, quint8 idComponente,
                   float cabeceo, float alabeo, float guinada);
QByteArray estadoSistema(quint8 idSistema, quint8 idComponente,
                         quint16 voltaje, quint16 corriente, quint8 bateriaRestante);
QByteArray estadoBateria(quint8 idSistema, quint8 idComponente,
                         float voltaje, float corriente, qint8 restante);
QByteArray cambioEstado(quint8 idSistema, quint8 idComponente,
                        quint8 severidad, const QString &texto);

/// Mensajes de plan de vuelo.
QByteArray contadorMision(quint8 idSistema, quint8 idComponente,
                          quint16 contador, quint8 idMision = 0);
QByteArray itemMisionInt(quint8 idSistema, quint8 idComponente,
                         quint16 indice, quint16 comando, quint8 marco,
                         qint32 x, qint32 y, float z,
                         float p1 = 0, float p2 = 0, float p3 = 0, float p4 = 0,
                         quint8 actual = 0, quint8 autocontinuo = 1, quint8 idMision = 0);
QByteArray ackMision(quint8 idSistema, quint8 idComponente,
                     quint8 resultado, quint8 idMision = 0);
QByteArray ackComando(quint8 idSistema, quint8 idComponente,
                      quint16 comando, quint8 resultado);

/// Parámetros.
QByteArray parametroValor(quint8 idSistema, quint8 idComponente,
                          const QByteArray &idParametro,
                          float valor, quint8 tipo = 9 /*FLOAT*/, quint16 contador = 0,
                          quint16 total = 0);
QByteArray parametroLista(quint8 idSistema, quint8 idComponente, quint8 idMision = 0);

/// Escribe un flotante en formato little-endian.
void escribirFlotante(QByteArray &carga, int desplazamiento, float valor);
void escribirEntero(QByteArray &carga, int desplazamiento, quint32 valor);
void escribirCorto(QByteArray &carga, int desplazamiento, quint16 valor);

} // namespace FabricaTramasMAVLink

#endif // FABRICATRAMASMAVLINK_H
