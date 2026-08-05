// ============================================================================
//  ListaMision: lista de elementos del plan de vuelo.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic

Item {
    id: lista

    property var modelo: null
    property int itemSeleccionado: -1
    signal seleccionarItem(int indice)

    Column {
        anchors.fill: parent
        anchors.margins: screenTools.escala(10)
        spacing: screenTools.escala(8)

        Text {
            text: "ELEMENTOS DEL PLAN"
            color: paletteEstalingrado.textoSecundario
            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.8
            font.weight: Font.DemiBold
            font.capitalization: Font.AllUppercase
            font.letterSpacing: 1.5
        }

        Rectangle {
            width: parent.width
            height: 1
            color: paletteEstalingrado.borde
        }

        ListView {
            id: vistaLista
            width: parent.width
            height: parent.height - screenTools.escala(44)
            clip: true
            model: lista.modelo
            spacing: screenTools.escala(4)

            delegate: Rectangle {
                id: fila
                property bool seleccionado: index === lista.itemSeleccionado
                width: vistaLista.width
                height: screenTools.escala(38)
                radius: screenTools.escala(4)
                color: seleccionado ? paletteEstalingrado.azulOscuro
                                    : (index % 2 === 0 ? paletteEstalingrado.negroSuperficie
                                                       : paletteEstalingrado.negroElevado)
                border.color: seleccionado ? paletteEstalingrado.azulPrimario : "transparent"
                border.width: 1

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        lista.itemSeleccionado = index
                        lista.seleccionarItem(index)
                    }
                }

                Row {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.leftMargin: screenTools.escala(8)
                    anchors.rightMargin: screenTools.escala(8)
                    spacing: screenTools.escala(8)

                    Text {
                        width: screenTools.escala(26)
                        text: index
                        color: paletteEstalingrado.azulPrimario
                        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
                        font.weight: Font.DemiBold
                        font.family: "Consolas, monospace"
                    }

                    Text {
                        width: parent.width - screenTools.escala(70)
                        elide: Text.ElideRight
                        text: descripcion
                        color: seleccionado ? paletteEstalingrado.textoPrincipal
                                            : paletteEstalingrado.textoSecundario
                        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
                        verticalAlignment: Text.AlignVCenter
                    }

                    Rectangle {
                        visible: esComplejo
                        width: screenTools.escala(26)
                        height: screenTools.escala(18)
                        radius: 3
                        color: paletteEstalingrado.conAlfa(paletteEstalingrado.cianAcento, 0.18)
                        Text {
                            anchors.centerIn: parent
                            text: "P"
                            color: paletteEstalingrado.cianAcento
                            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.6
                            font.weight: Font.DemiBold
                        }
                    }
                }
            }
        }
    }
}
