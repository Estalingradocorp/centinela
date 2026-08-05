// ============================================================================
//  CampoTextoEstalingrado: campo de texto con la estética de la aplicación.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic

TextField {
    id: campo

    property string etiqueta: ""

    implicitHeight: screenTools.escala(40)
    color: paletteEstalingrado.textoPrincipal
    placeholderTextColor: paletteEstalingrado.textoApagado
    font.pixelSize: screenTools.altoFuentePredeterminada()
    padding: screenTools.escala(10)
    selectByMouse: true

    background: Rectangle {
        radius: screenTools.escala(4)
        color: paletteEstalingrado.negroFondo
        border.color: campo.activeFocus ? paletteEstalingrado.azulPrimario : paletteEstalingrado.borde
        border.width: campo.activeFocus ? 2 : 1

        Text {
            visible: campo.etiqueta !== "" && campo.text === "" && !campo.activeFocus
            text: campo.etiqueta
            color: paletteEstalingrado.textoApagado
            font.pixelSize: screenTools.altoFuentePredeterminada()
            anchors.fill: parent
            anchors.leftMargin: screenTools.escala(10)
            verticalAlignment: Text.AlignVCenter
        }
    }
}
