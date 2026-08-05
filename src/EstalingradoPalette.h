// ============================================================================
//  EstalingradoPalette: sistema de tema de la identidad visual.
//
//  Define la paleta negro/azul corporativa y la expone a QML como propiedades
//  coloreadas. Todas las vistas deben usar esta paleta y nunca colores fijos,
//  garantizando una apariencia consistente y fácil de mantener.
// ============================================================================

#ifndef ESTALINGRADOPALETTE_H
#define ESTALINGRADOPALETTE_H

#include <QObject>
#include <QColor>
#include <QVector>

class EstalingradoPalette : public QObject
{
    Q_OBJECT

    // --- Colores de fondo (escalas de negro) ---------------------------
    Q_PROPERTY(QColor negroFondo       READ negroFondo       CONSTANT)
    Q_PROPERTY(QColor negroSuperficie  READ negroSuperficie  CONSTANT)
    Q_PROPERTY(QColor negroElevado     READ negroElevado     CONSTANT)
    Q_PROPERTY(QColor negroSombra      READ negroSombra      CONSTANT)

    // --- Colores de acento (escalas de azul) ---------------------------
    Q_PROPERTY(QColor azulPrimario     READ azulPrimario     CONSTANT)
    Q_PROPERTY(QColor azulSecundario   READ azulSecundario   CONSTANT)
    Q_PROPERTY(QColor azulOscuro       READ azulOscuro       CONSTANT)
    Q_PROPERTY(QColor cianAcento       READ cianAcento       CONSTANT)

    // --- Colores de texto ------------------------------------------------
    Q_PROPERTY(QColor textoPrincipal   READ textoPrincipal   CONSTANT)
    Q_PROPERTY(QColor textoSecundario  READ textoSecundario  CONSTANT)
    Q_PROPERTY(QColor textoApagado     READ textoApagado     CONSTANT)

    // --- Bordes y separadores --------------------------------------------
    Q_PROPERTY(QColor borde            READ borde            CONSTANT)
    Q_PROPERTY(QColor bordeSuave       READ bordeSuave       CONSTANT)

    // --- Colores de estado ------------------------------------------------
    Q_PROPERTY(QColor exito            READ exito            CONSTANT)
    Q_PROPERTY(QColor advertencia      READ advertencia      CONSTANT)
    Q_PROPERTY(QColor error            READ error            CONSTANT)
    Q_PROPERTY(QColor informacion      READ informacion      CONSTANT)

public:
    explicit EstalingradoPalette(QObject *parent = nullptr);

    QColor negroFondo()      const { return _negroFondo; }
    QColor negroSuperficie() const { return _negroSuperficie; }
    QColor negroElevado()    const { return _negroElevado; }
    QColor negroSombra()     const { return _negroSombra; }

    QColor azulPrimario()    const { return _azulPrimario; }
    QColor azulSecundario()  const { return _azulSecundario; }
    QColor azulOscuro()      const { return _azulOscuro; }
    QColor cianAcento()      const { return _cianAcento; }

    QColor textoPrincipal()  const { return _textoPrincipal; }
    QColor textoSecundario() const { return _textoSecundario; }
    QColor textoApagado()    const { return _textoApagado; }

    QColor borde()           const { return _borde; }
    QColor bordeSuave()      const { return _bordeSuave; }

    QColor exito()           const { return _exito; }
    QColor advertencia()     const { return _advertencia; }
    QColor error()           const { return _error; }
    QColor informacion()     const { return _informacion; }

    /// Devuelve una versión translúcida de un color.
    Q_INVOKABLE QColor conAlfa(const QColor &color, qreal alfa) const;

    /// Lista de colores base de la identidad (para gráficas y estado).
    Q_INVOKABLE QStringList listaColoresBase() const;

private:
    QColor _negroFondo;
    QColor _negroSuperficie;
    QColor _negroElevado;
    QColor _negroSombra;

    QColor _azulPrimario;
    QColor _azulSecundario;
    QColor _azulOscuro;
    QColor _cianAcento;

    QColor _textoPrincipal;
    QColor _textoSecundario;
    QColor _textoApagado;

    QColor _borde;
    QColor _bordeSuave;

    QColor _exito;
    QColor _advertencia;
    QColor _error;
    QColor _informacion;
};

#endif // ESTALINGRADOPALETTE_H
