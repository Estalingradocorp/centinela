// ============================================================================
//  VistaAjustes: configuración de la aplicación.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import "../QmlControls"

Item {
    id: vista

    Flickable {
        anchors.fill: parent
        contentHeight: columnaAjustes.height + screenTools.escala(40)
        clip: true

        Column {
            id: columnaAjustes
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: screenTools.escala(24)
            spacing: screenTools.escala(20)

            // --- Encabezado -------------------------------------------------
            Text {
                text: "Ajustes"
                color: paletteEstalingrado.textoPrincipal
                font.pixelSize: screenTools.altoFuentePredeterminada() * 1.8
                font.weight: Font.Light
            }
            Text {
                text: "Configura la aplicación de Estalingrado Corp. Los cambios se guardan automáticamente."
                color: paletteEstalingrado.textoSecundario
                font.pixelSize: screenTools.altoFuentePredeterminada()
                width: parent.width
                wrapMode: Text.Wrap
            }

            // --- Mapas ---------------------------------------------------------
            PanelEstalingrado {
                width: parent.width
                height: screenTools.escala(190)
                titulo: "Mapas"

                Column {
                    anchors.fill: parent
                    spacing: screenTools.escala(14)

                    Text {
                        text: "Tipo de mapa base"
                        color: paletteEstalingrado.textoSecundario
                        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
                    }

                    Row {
                        spacing: screenTools.escala(10)
                        BotonEstalingrado {
                            etiqueta: "Ortofoto"
                            variante: gestorMapa.proveedor === gestorMapa.Ortofoto
                                      ? "primario" : "secundario"
                            compacto: true
                            onAccionado: gestorMapa.setProveedor(gestorMapa.Ortofoto)
                        }
                        BotonEstalingrado {
                            etiqueta: "Calles"
                            variante: gestorMapa.proveedor === gestorMapa.Calles
                                      ? "primario" : "secundario"
                            compacto: true
                            onAccionado: gestorMapa.setProveedor(gestorMapa.Calles)
                        }
                        BotonEstalingrado {
                            etiqueta: "Híbrido"
                            variante: gestorMapa.proveedor === gestorMapa.Hibrido
                                      ? "primario" : "secundario"
                            compacto: true
                            onAccionado: gestorMapa.setProveedor(gestorMapa.Hibrido)
                        }
                    }

                    Row {
                        spacing: screenTools.escala(10)
                        CheckBox {
                            id: casillaSinConexion
                            checked: gestorMapa.modoSinConexion
                            text: ""
                            onCheckedChanged: gestorMapa.setModoSinConexion(checked)
                        }
                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Modo sin conexión (usa únicamente la caché de teselas)"
                            color: paletteEstalingrado.textoPrincipal
                            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.9
                        }
                    }
                }
            }

            // --- Idioma --------------------------------------------------------
            PanelEstalingrado {
                width: parent.width
                height: screenTools.escala(120)
                titulo: "Idioma"

                Column {
                    anchors.fill: parent
                    spacing: screenTools.escala(10)

                    Text {
                        text: "Centinela está completamente traducido al español."
                        color: paletteEstalingrado.textoPrincipal
                        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.9
                        wrapMode: Text.Wrap
                        width: parent.width
                    }
                    Text {
                        text: "Idioma activo: Español (es)"
                        color: paletteEstalingrado.cianAcento
                        font.pixelSize: screenTools.altoFuentePredeterminada()
                        font.weight: Font.DemiBold
                    }
                }
            }

            // --- Acerca de --------------------------------------------------------
            PanelEstalingrado {
                width: parent.width
                height: screenTools.escala(170)
                titulo: "Acerca de"

                Column {
                    anchors.fill: parent
                    spacing: screenTools.escala(8)

                    Row {
                        spacing: screenTools.escala(14)
                        Image {
                            source: "qrc:/imagenes/centinela_logo.svg"
                            sourceSize.width: screenTools.escala(52)
                            sourceSize.height: screenTools.escala(52)
                        }
                        Column {
                            spacing: 2
                            Text {
                                text: "Centinela v1.0.0"
                                color: paletteEstalingrado.textoPrincipal
                                font.pixelSize: screenTools.altoFuentePredeterminada() * 1.05
                                font.weight: Font.DemiBold
                            }
                            Text {
                                text: "Estalingrado Corp. — Tecnología e innovación"
                                color: paletteEstalingrado.textoSecundario
                                font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
                            }
                        }
                    }

                    Text {
                        text: "Software original de estación de control de tierra. Arquitectura modular inspirada en las buenas prácticas de sistemas de control de misiones."
                        color: paletteEstalingrado.textoApagado
                        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
                        wrapMode: Text.Wrap
                        width: parent.width
                    }
                }
            }
        }
    }
}
