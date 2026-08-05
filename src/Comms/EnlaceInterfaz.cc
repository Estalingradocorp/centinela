#include "Comms/EnlaceInterfaz.h"

EnlaceInterfaz::EnlaceInterfaz(GestorEnlaces *gestor, QObject *parent)
    : QObject(parent)
    , _gestor(gestor)
{
}

void EnlaceInterfaz::marcarRecepcion(qint64 cantidad)
{
    _ultimoMensajeRecibido = QDateTime::currentDateTimeUtc();
    _bytesRecibidos += cantidad;
}

void EnlaceInterfaz::marcarEnvio(qint64 cantidad)
{
    _bytesEnviados += cantidad;
}
