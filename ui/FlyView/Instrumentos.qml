// ============================================================================
//  Instrumentos: panel de instrumentos de vuelo.
//  Presenta actitud, rumbo, altitud, velocidad y batería del vehículo activo.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import "../QmlControls"

Item {
    id: panel

    property var vehiculo: gestorVehiculos.vehiculoActivo

    Column {
        anchors.fill: parent
        anchors.margins: screenTools.escala(12)
        spacing: screenTools.escala(10)

        // --- Indicador de actitud (horizonte artificial simplificado) ------
        PanelEstalingrado {
            id: panelActitud
            width: parent.width
            height: screenTools.escala(150)
            mostrarTitulo: false

            Item {
                anchors.fill: parent
                clip: true

                // Cielo
                Rectangle {
                    anchors.top: parent.top
                    anchors.left: parent.left
                    anchors.right: parent.right
                    height: parent.height / 2
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "#0A2A4A" }
                        GradientStop { position: 1.0; color: "#123B66" }
                    }
                }
                // Tierra
                Rectangle {
                    anchors.bottom: parent.bottom
                    anchors.left: parent.left
                    anchors.right: parent.right
                    height: parent.height / 2
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "#0E1A14" }
                        GradientStop { position: 1.0; color: "#0A140F" }
                    }
                }
                // Línea del horizonte, inclinada según alabeo
                Rectangle {
                    id: lineaHorizonte
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: parent.width * 1.6
                    height: 2
                    color: paletteEstalingrado.textoPrincipal
                    y: parent.height / 2
                    rotation: panel.vehiculo ? panel.vehiculo.alabeo : 0
                }
                // Marcas de cabeceo
                Repeater {
                    model: 5
                    Rectangle {
                        x: parent.x + parent.width / 2 - 2
                        y: lineaHorizonte.y - 15 * (index - 2)
                        width: 4
                        height: 10
                        color: paletteEstalingrado.textoSecundario
                        opacity: 0.6
                    }
                }
                // Círculo central y cruz de referencia
                Rectangle {
                    anchors.centerIn: parent
                    width: screenTools.escala(54)
                    height: screenTools.escala(54)
                    radius: width / 2
                    color: "transparent"
                    border.color: paletteEstalingrado.cianAcento
                    border.width: 2
                }
                Rectangle {
                    anchors.centerIn: parent
                    width: 3
                    height: screenTools.escala(22)
                    color: paletteEstalingrado.cianAcento
                }

                Text {
                    anchors.top: parent.top
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.topMargin: screenTools.escala(6)
                    text: panel.vehiculo ? panel.vehiculo.modoVuelo : "SIN VEHÍCULO"
                    color: paletteEstalingrado.textoPrincipal
                    font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
                    font.weight: Font.DemiBold
                    font.capitalization: Font.AllUppercase
                    font.letterSpacing: 1.5
                }
            }
        }

        // --- Rumbo (brújula) -------------------------------------------------
        PanelEstalingrado {
            width: parent.width
            height: screenTools.escala(64)
            mostrarTitulo: false

            Item {
                anchors.fill: parent
                clip: true

                Repeater {
                    model: 12
                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.horizontalCenterOffset: (index - 5) * (parent.width / 10)
                        anchors.verticalCenter: parent.verticalCenter
                        width: 1
                        height: index % 3 === 0 ? screenTools.escala(22) : screenTools.escala(12)
                        color: paletteEstalingrado.textoSecundario
                        opacity: 0.7
                    }
                }

                Text {
                    anchors.centerIn: parent
                    text: panel.vehiculo ? panel.vehiculo.rumbo.toFixed(0) + "°" : "--°"
                    color: paletteEstalingrado.textoPrincipal
                    font.pixelSize: screenTools.altoFuentePredeterminada() * 1.3
                    font.weight: Font.Light
                    font.family: "Consolas, monospace"
                }
            }
        }

        // --- Valores de telemetría --------------------------------------------
        Grid {
            columns: 2
            width: parent.width
            spacing: screenTools.escala(8)

            EtiquetaValor {
                width: parent.width / 2 - 4
                etiqueta: "ALTITUD"
                valor: panel.vehiculo ? panel.vehiculo.altitudRelativa.toFixed(1) : "--"
                unidad: "m"
            }
            EtiquetaValor {
                width: parent.width / 2 - 4
                etiqueta: "VELOCIDAD"
                valor: panel.vehiculo ? panel.vehiculo.velocidadTierra.toFixed(1) : "--"
                unidad: "m/s"
                alineadoDerecha: true
            }
            EtiquetaValor {
                width: parent.width / 2 - 4
                etiqueta: "BATERÍA"
                valor: panel.vehiculo ? panel.vehiculo.nivelBateria.toFixed(0) : "--"
                unidad: "%"
                colorValor: panel.vehiculo && panel.vehiculo.nivelBateria < 25
                            ? paletteEstalingrado.error : paletteEstalingrado.textoPrincipal
            }
            EtiquetaValor {
                width: parent.width / 2 - 4
                etiqueta: "VOLTAJE"
                valor: panel.vehiculo ? panel.vehiculo.voltajeBateria.toFixed(2) : "--"
                unidad: "V"
                alineadoDerecha: true
            }
        }

        Item { height: 1; width: parent.width }

        // --- Resumen de misión -------------------------------------------------
        EtiquetaValor {
            width: parent.width
            etiqueta: "PUNTOS DE MISIÓN"
            valor: panel.vehiculo && panel.vehiculo.gestorMision
                   ? panel.vehiculo.gestorMision.cantidadItems().toString() : "0"
            tamanoValor: screenTools.altoFuentePredeterminada()
        }
        EtiquetaValor {
            width: parent.width
            etiqueta: "DISTANCIA ESTIMADA"
            valor: panel.vehiculo && panel.vehiculo.gestorMision
                   ? panel.vehiculo.gestorMision.distanciaTotalMetros().toFixed(0) : "0"
            unidad: "m"
            tamanoValor: screenTools.altoFuentePredeterminada()
        }
    }
}
