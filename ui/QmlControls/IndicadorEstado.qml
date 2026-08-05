// ============================================================================
//  IndicadorEstado: luz de estado (LED) para enlaces y vehículos.
// ============================================================================

import QtQuick

Item {
    id: control

    property color color: paletteEstalingrado.textoApagado
    property bool parpadeando: false
    property real tamano: screenTools.escala(10)

    implicitWidth: tamano
    implicitHeight: tamano

    Rectangle {
        id: nucleo
        anchors.fill: parent
        radius: width / 2
        color: control.color
        opacity: 0.85

        Rectangle {
            anchors.fill: parent
            radius: width / 2
            color: "transparent"
            border.color: control.color
            border.width: 2
            anchors.margins: -2
            opacity: 0.4
        }
    }

    SequentialAnimation on opacity {
        running: control.parpadeando
        loops: Animation.Infinite
        NumberAnimation { to: 0.25; duration: 500 }
        NumberAnimation { to: 1.0; duration: 500 }
    }
}
