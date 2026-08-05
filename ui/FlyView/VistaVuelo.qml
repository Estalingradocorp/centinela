// ============================================================================
//  VistaVuelo: vista de operación de vuelo.
//  Mapa en vivo + instrumentos + comandos de vuelo.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import QtPositioning
import "../QmlControls"

Item {
    id: vista

    function inicializarVista() {
        mapaVuelo.reencuadrar()
    }

    // --- Mapa principal ------------------------------------------------------
    MapaVuelo {
        id: mapaVuelo
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.bottom: barraAcciones.top
        anchors.right: panelInstrumentos.left
    }

    // --- Panel de instrumentos ------------------------------------------------
    Rectangle {
        id: panelInstrumentos
        anchors.top: parent.top
        anchors.bottom: barraAcciones.top
        anchors.right: parent.right
        width: screenTools.escala(280)
        color: paletteEstalingrado.negroSuperficie
        border.color: paletteEstalingrado.borde
        border.width: 1

        Instrumentos {
            anchors.fill: parent
        }
    }

    // --- Barra de acciones de vuelo --------------------------------------------
    Rectangle {
        id: barraAcciones
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: screenTools.escala(58)
        color: paletteEstalingrado.negroSuperficie
        border.color: paletteEstalingrado.borde
        border.width: 1

        Row {
            anchors.fill: parent
            anchors.margins: screenTools.escala(10)
            spacing: screenTools.escala(10)

            BotonEstalingrado {
                id: botonArmar
                width: screenTools.escala(120)
                etiqueta: "Armar"
                variante: "exito"
                habilitado: gestorVehiculos.vehiculoActivo !== undefined
                onAccionado: {
                    if (gestorVehiculos.vehiculoActivo) gestorVehiculos.vehiculoActivo.armar(true)
                }
            }

            BotonEstalingrado {
                width: screenTools.escala(150)
                etiqueta: "Despegar"
                variante: "primario"
                habilitado: gestorVehiculos.vehiculoActivo !== undefined
                onAccionado: {
                    if (gestorVehiculos.vehiculoActivo) gestorVehiculos.vehiculoActivo.despegar(100)
                }
            }

            BotonEstalingrado {
                width: screenTools.escala(150)
                etiqueta: "Aterrizar"
                variante: "secundario"
                habilitado: gestorVehiculos.vehiculoActivo !== undefined
                onAccionado: {
                    if (gestorVehiculos.vehiculoActivo) gestorVehiculos.vehiculoActivo.aterrizar()
                }
            }

            BotonEstalingrado {
                width: screenTools.escala(100)
                etiqueta: "RTL"
                variante: "secundario"
                habilitado: gestorVehiculos.vehiculoActivo !== undefined
                onAccionado: {
                    if (gestorVehiculos.vehiculoActivo) gestorVehiculos.vehiculoActivo.cambiarModo("RTL")
                }
            }

            Item { width: 1; height: 1 }

            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "Enlaces de prueba: "
                color: paletteEstalingrado.textoSecundario
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.8
            }

            BotonEstalingrado {
                id: botonSimulacion
                width: screenTools.escala(170)
                etiqueta: gestorEnlaces.cantidadEnlacesConectadosProp > 0
                          ? "Detener simulación" : "Conectar simulación"
                variante: "secundario"
                compacto: true
                onAccionado: {
                    if (gestorEnlaces.cantidadEnlacesConectadosProp === 0) {
                        gestorEnlaces.conectarSimulacion()
                        gestorEnlaces.iniciarVueloSimulado()
                    } else {
                        gestorEnlaces.desconectarSimulacion()
                    }
                }
            }
        }
    }
}