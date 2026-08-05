// ============================================================================
//  CrcExtraMAVLink: semillas CRC específicas de cada mensaje MAVLink.
//  Corresponden a la tabla "crc_extra" de la especificación MAVLink v2
//  para el subconjunto de mensajes que soporta Centinela.
// ============================================================================

#ifndef CRCEXTRAMAVLINK_H
#define CRCEXTRAMAVLINK_H

#include <QtGlobal>

namespace CrcExtraMAVLink {

inline quint8 crcExtra(quint32 idMensaje)
{
    switch (idMensaje) {
    case 0:   return 50;    // HEARTBEAT
    case 1:   return 124;   // SYS_STATUS
    case 2:   return 137;   // SYSTEM_TIME
    case 24:  return 24;    // GPS_RAW_INT
    case 30:  return 39;    // ATTITUDE
    case 33:  return 104;   // GLOBAL_POSITION_INT
    case 39:  return 38;    // MISSION_ITEM_INT
    case 40:  return 85;    // MISSION_REQUEST_INT
    case 43:  return 132;   // MISSION_REQUEST_LIST
    case 44:  return 221;   // MISSION_COUNT
    case 47:  return 153;   // MISSION_ACK
    case 76:  return 152;   // COMMAND_LONG
    case 77:  return 143;   // COMMAND_ACK
    case 147: return 154;   // BATTERY_STATUS
    case 253: return 83;    // STATUSTEXT
    case 21:  return 159;   // PARAM_REQUEST_LIST
    case 22:  return 220;   // PARAM_VALUE
    case 23:  return 168;   // PARAM_SET
    default:  return 0;
    }
}

} // namespace CrcExtraMAVLink

#endif // CRCEXTRAMAVLINK_H
