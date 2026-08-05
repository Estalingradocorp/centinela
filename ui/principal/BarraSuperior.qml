// ============================================================================
//  BarraSuperior: barra de herramientas principal de Centinela.
//  Contiene el logotipo, el selector de vistas y el estado del sistema.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import "../QmlControls"

Item {
    id: barra

    property int vistaActiva: 0
    signal vistaSolicitada(int indice)

    height: screenTools.escala(52)

    Rectangle {
        anchors.fill: parent
        color: paletteEstalingrado.negroSuperficie
        border.color: paletteEstalingrado.borde
        border.width: 1

        // Línea de acento superior
        Rectangle {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 2
            color: paletteEstalingrado.azulPrimario
            opacity: 0.8
        }
    }

    // --- Logotipo ----------------------------------------------------------
    Row {
        anchors.left: parent.left
        anchors.leftMargin: screenTools.escala(14)
        anchors.verticalCenter: parent.verticalCenter
        spacing: screenTools.escala(10)

        Image {
            source: "qrc:/imagenes/centinela_logo.svg"
            sourceSize.width: screenTools.escala(38)
            sourceSize.height: screenTools.escala(38)
            anchors.verticalCenter: parent.verticalCenter
        }

        Column {
            anchors.verticalCenter: parent.verticalCenter
            spacing: 0

            Text {
                text: "CENTINELA"
                color: paletteEstalingrado.textoPrincipal
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.95
                font.weight: Font.DemiBold
                font.letterSpacing: 2.5
            }
            Text {
                text: "ESTALINGRADO CORP."
                color: paletteEstalingrado.textoApagado
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.62
                font.letterSpacing: 2
            }
        }
    }

    // --- Selector de vistas ------------------------------------------------
    Row {
        id: filaVistas
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.verticalCenter: parent.verticalCenter
        spacing: screenTools.escala(4)

        Repeater {
            model: [
                { nombre: "Vuelo",        icono: "" },
                { nombre: "Plan de vuelo", icono: "" },
                { nombre: "Ajustes",       icono: "" },
                { nombre: "Ayuda",         icono: "" }
            ]

            delegate: Rectangle {
                id: botonVista
                property bool seleccionado: index === barra.vistaActiva
                width: Math.max(screenTools.escala(86), textoVista.implicitWidth + screenTools.escala(24))
                height: screenTools.escala(34)
                radius: screenTools.escala(4)
                color: seleccionado ? paletteEstalingrado.azulOscuro : "transparent"
                anchors.verticalCenter: parent.verticalCenter

                MouseArea {
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: barra.vistaSolicitada(index)
                }

                Rectangle {
                    visible: seleccionado
                    anchors.top: parent.top
                    anchors.left: parent.left
                    anchors.right: parent.right
                    height: 2
                    color: paletteEstalingrado.cianAcento
                }

                Text {
                    id: textoVista
                    anchors.centerIn: parent
                    text: modelData.nombre
                    color: seleccionado ? paletteEstalingrado.textoPrincipal : paletteEstalingrado.textoSecundario
                    font.pixelSize: screenTools.altoFuentePredeterminada() * 0.9
                    font.weight: seleccionado ? Font.DemiBold : Font.Normal
                }
            }
        }
    }

    // --- Estado del sistema (derecha) ---------------------------------------
    Row {
        anchors.right: parent.right
        anchors.rightMargin: screenTools.escala(14)
        anchors.verticalCenter: parent.verticalCenter
        spacing: screenTools.escala(12)

        // Estado de enlaces
        Row {
            anchors.verticalCenter: parent.verticalCenter
            spacing: screenTools.escala(6)
            IndicadorEstado {
                anchors.verticalCenter: parent.verticalCenter
                color: gestorEnlaces.cantidadEnlacesConectadosProp > 0
                       ? paletteEstalingrado.exito
                       : paletteEstalingrado.textoApagado
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: gestorEnlaces.cantidadEnlacesConectadosProp > 0
                      ? "Conectado" : "Sin enlace"
                color: paletteEstalingrado.textoSecundario
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.8
            }
        }

        Rectangle {
            width: 1
            height: screenTools.escala(24)
            anchors.verticalCenter: parent.verticalCenter
            color: paletteEstalingrado.borde
        }

        // Estado del vehículo
        Column {
            anchors.verticalCenter: parent.verticalCenter
            spacing: 0

            Text {
                text: {
                    var v = gestorVehiculos.vehiculoActivo
                    return v ? v.tipoVehiculoTexto : "Sin vehículo"
                }
                color: paletteEstalingrado.textoPrincipal
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
                font.weight: Font.DemiBold
            }
            Text {
                text: {
                    var v = gestorVehiculos.vehiculoActivo
                    return v ? v.modoVuelo : "--"
                }
                color: paletteEstalingrado.textoApagado
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.7
            }
        }
    }
}
