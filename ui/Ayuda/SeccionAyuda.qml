// ============================================================================
//  SeccionAyuda: bloque de documentación reutilizable para la vista de ayuda.
// ============================================================================

import QtQuick

Item {
    id: seccion

    property string titulo: ""
    property var parrafos: []
    property int _altoEstimado: {
        var alto = screenTools.escala(30)
        for (var i = 0; i < parrafos.length; ++i)
            alto += parrafos[i].length * 0.02 * screenTools.altoFuentePredeterminada() + screenTools.escala(14)
        return alto
    }

    width: parent.width
    height: Math.max(columna.height + screenTools.escala(20), screenTools.escala(40))

    Column {
        id: columna
        anchors.left: parent.left
        anchors.right: parent.right
        spacing: screenTools.escala(8)

        Text {
            text: seccion.titulo
            color: paletteEstalingrado.cianAcento
            font.pixelSize: screenTools.altoFuentePredeterminada() * 1.15
            font.weight: Font.DemiBold
        }

        Rectangle {
            width: parent.width
            height: 1
            color: paletteEstalingrado.borde
        }

        Repeater {
            model: seccion.parrafos
            Text {
                width: parent.width
                text: modelData
                color: paletteEstalingrado.textoSecundario
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.95
                wrapMode: Text.Wrap
                lineHeight: 1.3
            }
        }
    }
}
