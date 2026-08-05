// ============================================================================
//  DialogoEstalingrado: cuadro de diálogo modal con la identidad corporativa.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Dialog {
    id: dialogo

    property string titulo: ""
    property string mensaje: ""
    property string textoAceptar: "Aceptar"
    property string textoCancelar: "Cancelar"
    property bool mostrarCancelar: true
    signal aceptado

    modal: true
    dim: true
    closePolicy: Popup.CloseOnEscape

    background: Rectangle {
        color: paletteEstalingrado.negroSuperficie
        radius: screenTools.escala(8)
        border.color: paletteEstalingrado.borde
        border.width: 1

        Rectangle {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 3
            radius: 2
            color: paletteEstalingrado.azulPrimario
        }
    }

    header: Text {
        text: dialogo.titulo
        color: paletteEstalingrado.textoPrincipal
        font.pixelSize: screenTools.altoFuentePredeterminada() * 1.1
        font.weight: Font.DemiBold
        leftPadding: screenTools.escala(16)
        topPadding: screenTools.escala(12)
    }

    contentItem: Text {
        text: dialogo.mensaje
        color: paletteEstalingrado.textoSecundario
        font.pixelSize: screenTools.altoFuentePredeterminada()
        leftPadding: screenTools.escala(16)
        rightPadding: screenTools.escala(16)
        wrapMode: Text.Wrap
        width: dialogo.width - screenTools.escala(32)
    }

    footer: RowLayout {
        spacing: screenTools.escala(10)
        Layout.fillWidth: true

        Item { Layout.fillWidth: true }

        BotonEstalingrado {
            id: botonCancelar
            visible: dialogo.mostrarCancelar
            etiqueta: dialogo.textoCancelar
            variante: "secundario"
            compacto: true
            onAccionado: dialogo.reject()
        }

        BotonEstalingrado {
            etiqueta: dialogo.textoAceptar
            variante: "primario"
            compacto: true
            onAccionado: {
                dialogo.aceptado()
                dialogo.accept()
            }
        }
    }
}
