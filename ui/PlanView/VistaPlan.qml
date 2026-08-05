// ============================================================================
//  VistaPlan: planificación y edición del plan de vuelo.
//  Lista de elementos + mapa de edición + panel de detalles.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import QtPositioning
import "../QmlControls"
import "../FlyView"

Item {
    id: vista

    // --- Modelo de misión del vehículo activo -------------------------------
    property var gestorMision: gestorVehiculos.vehiculoActivo
                               ? gestorVehiculos.vehiculoActivo.gestorMision : null

    property int itemSeleccionado: -1

    onGestorMisionChanged: itemSeleccionado = -1

    Connections {
        target: gestorVehiculos
        function onVehiculoActivoCambiado() {
            vista.gestorMision = gestorVehiculos.vehiculoActivo
                                 ? gestorVehiculos.vehiculoActivo.gestorMision : null
        }
    }

    // --- Barra de herramientas de planificación ------------------------------
    Rectangle {
        id: barraHerramientas
        z: 2
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: screenTools.escala(56)
        color: paletteEstalingrado.negroSuperficie
        border.color: paletteEstalingrado.borde
        border.width: 1

        Row {
            anchors.fill: parent
            anchors.margins: screenTools.escala(10)
            spacing: screenTools.escala(10)

            BotonEstalingrado {
                width: screenTools.escala(170)
                etiqueta: "Plan de ejemplo"
                variante: "primario"
                habilitado: vista.gestorMision !== null
                onAccionado: {
                    if (vista.gestorMision) {
                        vista.gestorMision.cargarPlanEjemplo()
                        vista.itemSeleccionado = -1
                    }
                }
            }

            BotonEstalingrado {
                width: screenTools.escala(140)
                etiqueta: "Agregar waypoint"
                variante: "secundario"
                habilitado: vista.gestorMision !== null
                onAccionado: {
                    if (vista.gestorMision) {
                        var coord = mapaVueloMapa.centroActual
                        vista.gestorMision.agregarWaypoint(coord.latitude, coord.longitude)
                    }
                }
            }

            BotonEstalingrado {
                width: screenTools.escala(150)
                etiqueta: "Agregar relevamiento"
                variante: "secundario"
                habilitado: vista.gestorMision !== null
                onAccionado: {
                    if (vista.gestorMision) {
                        var c = mapaVueloMapa.centroActual
                        vista.gestorMision.agregarRelevamiento(
                            c.latitude - 0.001, c.longitude - 0.001,
                            c.latitude + 0.001, c.longitude + 0.001)
                    }
                }
            }

            BotonEstalingrado {
                width: screenTools.escala(140)
                etiqueta: "Eliminar elemento"
                variante: "peligro"
                habilitado: vista.gestorMision !== null && vista.itemSeleccionado >= 0
                onAccionado: {
                    if (vista.gestorMision && vista.itemSeleccionado >= 0) {
                        vista.gestorMision.eliminarItem(vista.itemSeleccionado)
                        vista.itemSeleccionado = -1
                    }
                }
            }

            Item { width: 1; height: 1 }

            BotonEstalingrado {
                width: screenTools.escala(150)
                etiqueta: "Limpiar plan"
                variante: "plano"
                habilitado: vista.gestorMision !== null && vista.gestorMision.cantidadItems() > 0
                onAccionado: {
                    if (vista.gestorMision) vista.gestorMision.limpiar()
                    vista.itemSeleccionado = -1
                }
            }
        }
    }

    // --- Lista de elementos (izquierda) ----------------------------------------
    Rectangle {
        id: panelLista
        z: 1
        anchors.top: barraHerramientas.bottom
        anchors.bottom: barraInformacion.top
        anchors.left: parent.left
        width: screenTools.escala(300)
        color: paletteEstalingrado.negroFondo
        border.color: paletteEstalingrado.borde
        border.width: 1

        ListaMision {
            anchors.fill: parent
            modelo: vista.gestorMision
            itemSeleccionado: vista.itemSeleccionado
            onSeleccionarItem: vista.itemSeleccionado = indice
        }
    }

    // --- Mapa de edición (centro) ------------------------------------------------
    MapaVuelo {
        id: mapaVueloMapa
        anchors.top: barraHerramientas.bottom
        anchors.bottom: barraInformacion.top
        anchors.left: panelLista.right
        anchors.right: panelEditor.left
        modoEdicion: vista.gestorMision !== null

        property var centroActual: QtPositioning.coordinate(
            gestorMapa.posicionInicioProp.latitude,
            gestorMapa.posicionInicioProp.longitude)

        onPuntoAgregado: {
            if (vista.gestorMision) vista.gestorMision.agregarWaypoint(latitud, longitud)
        }
    }

    // --- Editor de detalles (derecha) --------------------------------------------
    Rectangle {
        id: panelEditor
        z: 1
        anchors.top: barraHerramientas.bottom
        anchors.bottom: barraInformacion.top
        anchors.right: parent.right
        width: screenTools.escala(300)
        color: paletteEstalingrado.negroFondo
        border.color: paletteEstalingrado.borde
        border.width: 1

        EditorMision {
            anchors.fill: parent
            modelo: vista.gestorMision
            indiceSeleccionado: vista.itemSeleccionado
            onIndiceSeleccionadoChanged: actualizar()
            Component.onCompleted: actualizar()
        }
    }

    // --- Barra de información del plan ---------------------------------------------
    Rectangle {
        id: barraInformacion
        z: 2
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: screenTools.escala(34)
        color: paletteEstalingrado.negroSuperficie
        border.color: paletteEstalingrado.borde
        border.width: 1

        Row {
            anchors.fill: parent
            anchors.leftMargin: screenTools.escala(14)
            spacing: screenTools.escala(24)

            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: vista.gestorMision
                      ? "Elementos: " + vista.gestorMision.cantidadItems()
                      : "Sin plan activo"
                color: paletteEstalingrado.textoSecundario
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.8
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: vista.gestorMision
                      ? "Comandos generados: " + vista.gestorMision.cantidadComandos()
                      : ""
                color: paletteEstalingrado.textoSecundario
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.8
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: vista.gestorMision
                      ? "Distancia estimada: " + vista.gestorMision.distanciaTotalMetros().toFixed(0) + " m"
                      : ""
                color: paletteEstalingrado.textoSecundario
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.8
            }

            Item { width: 1; height: 1 }

            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "Haz clic sobre el mapa para agregar puntos"
                color: paletteEstalingrado.textoApagado
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.8
            }
        }
    }
}
