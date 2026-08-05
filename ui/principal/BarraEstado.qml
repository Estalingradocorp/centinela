// ============================================================================
//  BarraEstado: barra inferior con información del sistema.
// ============================================================================

import QtQuick

Item {
    id: barra

    height: screenTools.escala(26)

    Rectangle {
        anchors.fill: parent
        color: paletteEstalingrado.negroSuperficie
        border.color: paletteEstalingrado.borde
        border.width: 1
    }

    Row {
        anchors.left: parent.left
        anchors.leftMargin: screenTools.escala(14)
        anchors.verticalCenter: parent.verticalCenter
        spacing: screenTools.escala(20)

        Text {
            text: "Centinela v1.0.0"
            color: paletteEstalingrado.textoApagado
            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.72
        }

        Text {
            text: "© Estalingrado Corp."
            color: paletteEstalingrado.textoApagado
            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.72
        }
    }

    Row {
        anchors.right: parent.right
        anchors.rightMargin: screenTools.escala(14)
        anchors.verticalCenter: parent.verticalCenter
        spacing: screenTools.escala(20)

        Text {
            text: "Idioma: Español"
            color: paletteEstalingrado.textoApagado
            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.72
        }

        Text {
            text: "Enlaces: " + gestorEnlaces.cantidadEnlacesProp + " · Vehículos: " + gestorVehiculos.cantidadVehiculos
            color: paletteEstalingrado.textoApagado
            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.72
        }

        Text {
            text: "Mensajes: " + gestorEnlaces.protocolo().mensajesDecodificadosProp
            color: paletteEstalingrado.textoApagado
            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.72
        }
    }
}
