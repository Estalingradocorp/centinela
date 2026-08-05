#include "ScreenTools.h"

#include <QGuiApplication>
#include <QScreen>

ScreenTools::ScreenTools(QObject *parent)
    : QObject(parent)
{
    const QScreen *pantalla = QGuiApplication::primaryScreen();
    if (pantalla) {
        const qreal alto = pantalla->geometry().height();
        _relacionEscala = qBound(0.6, alto / referenciaAlta(), 2.5);
    }
    _altoFuente = 14.0 * _relacionEscala;
    _margenPequeno = 4.0 * _relacionEscala;
    _margenMedio = 8.0 * _relacionEscala;
    _margenGrande = 16.0 * _relacionEscala;
}

qreal ScreenTools::escala(qreal valor) const
{
    return valor * _relacionEscala;
}
