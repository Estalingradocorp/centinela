// ============================================================================
//  EditorMision: panel de información del elemento de misión seleccionado.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import QtPositioning
import "../QmlControls"

Item {
    id: editor

    property var modelo: null
    property int indiceSeleccionado: -1

    function actualizar() {
        var hay = modelo !== null && indiceSeleccionado >= 0 && indiceSeleccionado < modelo.cantidadItems()
        panelDetalle.visible = hay
        mensajeVacio.visible = !hay
        if (!hay) return

        textoDescripcion.text = modelo.descripcionItem(indiceSeleccionado)
        var idx = modelo.index(indiceSeleccionado, 0)
        var coord = modelo.data(idx, Qt.UserRole + 3)
        if (coord && coord.isValid) {
            textoLatitud.text = coord.latitude.toFixed(7)
            textoLongitud.text = coord.longitude.toFixed(7)
        } else {
            textoLatitud.text = "--"
            textoLongitud.text = "--"
        }
    }

    PanelEstalingrado {
        id: panelDetalle
        anchors.fill: parent
        anchors.margins: screenTools.escala(10)
        titulo: "DETALLE DEL ELEMENTO"
        visible: false

        Column {
            anchors.fill: parent
            spacing: screenTools.escala(12)

            Text {
                id: textoDescripcion
                width: parent.width
                color: paletteEstalingrado.textoPrincipal
                font.pixelSize: screenTools.altoFuentePredeterminada() * 1.1
                font.weight: Font.DemiBold
                wrapMode: Text.Wrap
            }

            Text {
                text: "COORDENADAS"
                color: paletteEstalingrado.textoApagado
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.7
                font.capitalization: Font.AllUppercase
                font.letterSpacing: 1
            }
            Text {
                id: textoLatitud
                width: parent.width
                color: paletteEstalingrado.cianAcento
                font.pixelSize: screenTools.altoFuentePredeterminada()
                font.family: "Consolas, monospace"
            }
            Text {
                id: textoLongitud
                width: parent.width
                color: paletteEstalingrado.cianAcento
                font.pixelSize: screenTools.altoFuentePredeterminada()
                font.family: "Consolas, monospace"
            }

            Rectangle {
                width: parent.width
                height: 1
                color: paletteEstalingrado.borde
            }

            Text {
                text: "Consejo: haz clic sobre el mapa para agregar un nuevo waypoint al plan."
                width: parent.width
                color: paletteEstalingrado.textoApagado
                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.8
                wrapMode: Text.Wrap
            }
        }
    }

    Text {
        id: mensajeVacio
        anchors.centerIn: parent
        text: "Selecciona un elemento del plan para ver sus detalles."
        color: paletteEstalingrado.textoApagado
        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
        wrapMode: Text.Wrap
        horizontalAlignment: Text.AlignHCenter
        width: parent.width - screenTools.escala(40)
    }
}
