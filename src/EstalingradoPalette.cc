#include "EstalingradoPalette.h"

EstalingradoPalette::EstalingradoPalette(QObject *parent)
    : QObject(parent)
{
    // --- Fondo: escala de negros con matiz azulado --------------------------
    _negroFondo      = QColor("#070B10");   // Fondo de ventanas
    _negroSuperficie = QColor("#0E1520");   // Paneles y tarjetas
    _negroElevado    = QColor("#16202E");   // Elementos elevados
    _negroSombra     = QColor("#04060A");   // Sombras profundas

    // --- Acento: escala de azules -------------------------------------------
    _azulPrimario   = QColor("#0091FF");    // Acción principal
    _azulSecundario = QColor("#1E6FFF");    // Acento secundario
    _azulOscuro     = QColor("#0A2A4A");    // Fondos de acento
    _cianAcento     = QColor("#00C8FF");    // Destellos y estados activos

    // --- Texto -----------------------------------------------------------------
    _textoPrincipal  = QColor("#E8F1FA");
    _textoSecundario = QColor("#8DA6BF");
    _textoApagado    = QColor("#4C6075");

    // --- Bordes ------------------------------------------------------------------
    _borde      = QColor("#1E2B3C");
    _bordeSuave = QColor("#14202E");

    // --- Estados -------------------------------------------------------------------
    _exito       = QColor("#2EE6A8");
    _advertencia = QColor("#FFC14D");
    _error       = QColor("#FF5A6E");
    _informacion = QColor("#0091FF");
}

QColor EstalingradoPalette::conAlfa(const QColor &color, qreal alfa) const
{
    QColor c(color);
    c.setAlphaF(qBound<qreal>(0.0, alfa, 1.0));
    return c;
}

QStringList EstalingradoPalette::listaColoresBase() const
{
    return {
        _azulPrimario.name(),
        _cianAcento.name(),
        _azulSecundario.name(),
        _exito.name(),
        _advertencia.name(),
        _error.name(),
    };
}
