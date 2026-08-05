// ============================================================================
//  EtiquetaValor: par etiqueta/valor para telemetría e instrumentos.
// ============================================================================

import QtQuick

Item {
    id: control

    property string etiqueta: ""
    property string valor: "--"
    property string unidad: ""
    property color colorValor: paletteEstalingrado.textoPrincipal
    property real tamanoValor: screenTools.altoFuentePredeterminada() * 1.6
    property bool alineadoDerecha: false

    implicitWidth: screenTools.escala(110)
    implicitHeight: screenTools.escala(46)

    Column {
        anchors.fill: parent
        spacing: 2

        Text {
            text: control.etiqueta
            color: paletteEstalingrado.textoApagado
            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.72
            font.capitalization: Font.AllUppercase
            font.letterSpacing: 1
            anchors.horizontalCenter: control.alineadoDerecha ? undefined : parent.horizontalCenter
            anchors.right: control.alineadoDerecha ? parent.right : undefined
        }

        Row {
            anchors.horizontalCenter: control.alineadoDerecha ? undefined : parent.horizontalCenter
            anchors.right: control.alineadoDerecha ? parent.right : undefined
            spacing: 4

            Text {
                text: control.valor
                color: control.colorValor
                font.pixelSize: control.tamanoValor
                font.weight: Font.Light
                font.family: "Consolas, monospace"
            }

            Text {
                visible: control.unidad !== ""
                text: control.unidad
                color: paletteEstalingrado.textoApagado
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.75
                anchors.baseline: parent.children[0].baseline
            }
        }
    }
}
