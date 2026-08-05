// ============================================================================
//  ProveedorImagenesTeselas: puente entre el QML y el caché de teselas.
//
//  Registrado como proveedor de imágenes "centinela". Cuando una vista QML
//  solicita "image://centinela/<proveedor>/<z>/<x>/<y>", este proveedor
//  devuelve la tesela de la caché o lanza su descarga y emite cacheCargada
//  para que la vista la recargue cuando esté lista.
// ============================================================================

#ifndef PROVEEDORIMAGENESTESELAS_H
#define PROVEEDORIMAGENESTESELAS_H

#include <QQuickImageProvider>
#include <QImage>

#include "Mapa/ProveedorTeselas.h"

class ProveedorImagenesTeselas : public QQuickImageProvider
{
public:
    explicit ProveedorImagenesTeselas(ProveedorTeselas *gestor);

    QImage requestImage(const QString &id, QSize *tamano, const QSize &tamanoSolicitado) override;

private:
    ProveedorTeselas *_gestor = nullptr;
};

#endif // PROVEEDORIMAGENESTESELAS_H