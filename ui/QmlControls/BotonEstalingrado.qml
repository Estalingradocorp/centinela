// ============================================================================
//  BotonEstalingrado: botón con la identidad visual corporativa.
//  Variantes: "primario", "secundario", "peligro", "exito".
// ============================================================================

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Basic

Item {
    id: control

    property string etiqueta: ""
    property string variante: "primario"  // primario | secundario | peligro | exito | plano
    property bool habilitado: true
    property bool compacto: false
    property string iconoFuente: ""       // ruta de icono (opcional)

    signal accionado

    implicitHeight: compacto ? screenTools.escala(32) : screenTools.escala(42)
    implicitWidth: Math.max(etiqueta !== "" ? etiqueta.length * (compacto ? 7 : 9) : 44,
                            compacto ? 0 : screenTools.escala(96))

    Rectangle {
        id: fondo
        anchors.fill: parent
        radius: screenTools.escala(4)
        color: {
            if (!control.habilitado) return paletteEstalingrado.negroElevado
            switch (control.variante) {
            case "secundario": return raton.presionado ? paletteEstalingrado.negroSombra : paletteEstalingrado.negroElevado
            case "peligro":    return raton.presionado ? "#8E2230" : "#C4303F"
            case "exito":      return raton.presionado ? "#0F9E6E" : "#17B98A"
            case "plano":      return raton.presionado ? paletteEstalingrado.negroElevado : "transparent"
            default:           return raton.presionado ? paletteEstalingrado.azulSecundario : paletteEstalingrado.azulPrimario
            }
        }
        border.color: control.variante === "secundario" ? paletteEstalingrado.borde
                      : control.variante === "plano" ? "transparent"
                      : Qt.darker(color, 0.6)
        border.width: 1

        Behavior on color { ColorAnimation { duration: 120 } }

        Rectangle {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: parent.height * 0.5
            radius: parent.radius
            color: "white"
            opacity: control.habilitado && !raton.presionado ? 0.08 : 0.0
        }
    }

    Row {
        anchors.centerIn: parent
        spacing: screenTools.escala(6)

        Image {
            visible: control.iconoFuente !== ""
            width: screenTools.escala(16)
            height: screenTools.escala(16)
            anchors.verticalCenter: parent.verticalCenter
            source: control.iconoFuente
        }

        Text {
            id: texto
            anchors.verticalCenter: parent.verticalCenter
            text: control.etiqueta
            color: {
                if (!control.habilitado) return paletteEstalingrado.textoApagado
                if (control.variante === "secundario") return paletteEstalingrado.textoPrincipal
                if (control.variante === "plano") return paletteEstalingrado.azulPrimario
                return "#FFFFFF"
            }
            font.pixelSize: screenTools.altoFuentePredeterminada() * (control.compacto ? 0.9 : 1.0)
            font.weight: Font.DemiBold
        }
    }

    MouseArea {
        id: raton
        anchors.fill: parent
        enabled: control.habilitado
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: if (control.habilitado) control.accionado()
    }
}
