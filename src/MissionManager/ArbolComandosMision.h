// ============================================================================
//  ArbolComandosMision: metadatos de los comandos de misión.
//  Centraliza el catálogo de comandos (nombre, descripción y si requiere
//  coordenada) para que la interfaz de edición pueda construirse de forma
//  declarativa, sin lógica dispersa.
// ============================================================================

#ifndef ARBOLCOMANDOSMISION_H
#define ARBOLCOMANDOSMISION_H

#include <QObject>
#include <QList>

struct InformacionComando {
    quint16 comando;
    QString nombre;
    QString descripcion;
    bool requiereCoordenada;
    QStringList parametros;
};

class ArbolComandosMision : public QObject
{
    Q_OBJECT

public:
    explicit ArbolComandosMision(QObject *parent = nullptr);

    /// Catálogo completo de comandos conocidos.
    const QList<InformacionComando> &comandos() const { return _comandos; }

    /// Devuelve la información de un comando o nulo si no existe.
    const InformacionComando *informacion(quint16 comando) const;

    /// Nombre legible de un comando (en español).
    Q_INVOKABLE QString nombreComando(int comando) const;

    /// Lista de nombres de todos los comandos (para menús).
    Q_INVOKABLE QStringList nombresComandos() const;

private:
    QList<InformacionComando> _comandos;
};

#endif // ARBOLCOMANDOSMISION_H
