// ============================================================================
//  ScreenTools: utilidades de tamaño y escala dependientes de la pantalla.
//  Todas las vistas deben dimensionarse con estas funciones para garantizar
//  un aspecto correcto en cualquier resolución.
// ============================================================================

#ifndef SCREENTOOLS_H
#define SCREENTOOLS_H

#include <QObject>

class ScreenTools : public QObject
{
    Q_OBJECT

public:
    explicit ScreenTools(QObject *parent = nullptr);

    /// Altura de la fuente predeterminada (en píxeles lógicos).
    Q_INVOKABLE qreal altoFuentePredeterminada() const { return _altoFuente; }
    Q_INVOKABLE qreal referenciaAlta() const { return 768.0; }
    Q_INVOKABLE qreal relacionEscala() const { return _relacionEscala; }
    Q_INVOKABLE bool esPantallaPequena() const { return _relacionEscala < 1.0; }

    Q_INVOKABLE qreal margenPequeno() const { return _margenPequeno; }
    Q_INVOKABLE qreal margenMedio() const { return _margenMedio; }
    Q_INVOKABLE qreal margenGrande() const { return _margenGrande; }

    /// Convierte un tamaño en unidades lógicas de la referencia a píxeles.
    Q_INVOKABLE qreal escala(qreal valor) const;

private:
    qreal _altoFuente = 16.0;
    qreal _relacionEscala = 1.0;
    qreal _margenPequeno = 4.0;
    qreal _margenMedio = 8.0;
    qreal _margenGrande = 16.0;
};

#endif // SCREENTOOLS_H
