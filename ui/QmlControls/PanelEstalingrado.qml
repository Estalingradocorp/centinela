// ============================================================================
//  PanelEstalingrado: contenedor con la estética de superficie de la app.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic

Item {
    id: panel

    property alias titulo: textoTitulo.text
    property bool mostrarTitulo: titulo !== ""
    property int radio: screenTools.escala(6)
    property color colorFondo: paletteEstalingrado.negroSuperficie
    property color colorBorde: paletteEstalingrado.borde

    default property alias contenido: contenidoInterno.data

    implicitWidth: screenTools.escala(220)
    implicitHeight: screenTools.escala(140)

    Rectangle {
        anchors.fill: parent
        radius: panel.radio
        color: panel.colorFondo
        border.color: panel.colorBorde
        border.width: 1

        Rectangle {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 1
            color: paletteEstalingrado.azulPrimario
            opacity: 0.35
        }

        Column {
            anchors.fill: parent
            anchors.margins: screenTools.escala(10)
            spacing: screenTools.escala(8)

            Text {
                id: textoTitulo
                visible: panel.mostrarTitulo
                text: ""
                color: paletteEstalingrado.textoSecundario
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
                font.weight: Font.DemiBold
                font.capitalization: Font.AllUppercase
                font.letterSpacing: 1.2
            }

            Item {
                id: contenidoInterno
                width: parent.width
                height: panel.mostrarTitulo ? parent.height - textoTitulo.height - screenTools.escala(8)
                                            : parent.height
            }
        }
    }
}
