#include "MissionManager/ItemMision.h"

ItemMision::ItemMision(quint16 comando, QObject *parent)
    : QObject(parent)
    , _comando(comando)
{
}
