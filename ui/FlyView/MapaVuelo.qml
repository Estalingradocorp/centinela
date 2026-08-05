// ============================================================================
//  MapaVuelo: componente de mapa de Centinela.
//
//  Trabaja en dos modos:
//    • En línea: usa el mapa de teselas (OpenStreetMap / ESRI, código abierto).
//    • Sin conexión: usa el lienzo MapaSinConexion (cuadrícula técnica).
//  En ambos casos se muestra el vehículo y la ruta de la misión.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import "../QmlControls"

Item {
    id: control

    // --- API pública -------------------------------------------------------
    property bool modoEdicion: false
    property bool mostrarRuta: true
    property color colorRuta: paletteEstalingrado.cianAcento

    signal puntoAgregado(double latitud, double longitud)

    // --- Vehículo seguido --------------------------------------------------
    property var vehiculoSeguido: gestorVehiculos.vehiculoActivo
    property bool usarSinConexion: false

    function recalcularModo() {
        usarSinConexion = gestorMapa.modoSinConexion || !gestorMapa.hayInternet()
    }

    function reencuadrar() {
        if (usarSinConexion) {
            mapaSinConexion.seguirVehiculo = true
            mapaSinConexion.reencuadrar()
        } else {
            mapaTeselas.reencuadrar()
        }
    }

    // --- Mapa en línea (teselas abiertas) ------------------------------------
    MapaTeselas {
        id: mapaTeselas
        anchors.fill: parent
        visible: !control.usarSinConexion
        vehiculo: control.vehiculoSeguido
        gestorMision: control.vehiculoSeguido
                      ? control.vehiculoSeguido.gestorMision : null
        mostrarRuta: control.mostrarRuta
    }

    // --- Mapa sin conexión ----------------------------------------------------
    MapaSinConexion {
        id: mapaSinConexion
        anchors.fill: parent
        visible: control.usarSinConexion
        vehiculo: control.vehiculoSeguido
        gestorMision: control.vehiculoSeguido
                      ? control.vehiculoSeguido.gestorMision : null
    }

    // --- Botón para reencuadrar al vehículo -----------------------------------
    BotonEstalingrado {
        id: botonSeguir
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: screenTools.escala(10)
        etiqueta: "Seguir vehículo"
        variante: "secundario"
        compacto: true
        onAccionado: control.reencuadrar()
    }

    // --- Insignia de modo sin conexión ------------------------------------------
    Rectangle {
        visible: control.usarSinConexion
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: screenTools.escala(10)
        height: screenTools.escala(24)
        width: textoInsignia.implicitWidth + screenTools.escala(16)
        radius: screenTools.escala(4)
        color: paletteEstalingrado.conAlfa(paletteEstalingrado.azulOscuro, 0.85)
        border.color: paletteEstalingrado.azulPrimario
        border.width: 1

        Text {
            id: textoInsignia
            anchors.centerIn: parent
            text: "MAPA SIN CONEXIÓN"
            color: paletteEstalingrado.cianAcento
            font.pixelSize: screenTools.altoFuentePredeterminada() * 0.7
            font.weight: Font.DemiBold
            font.letterSpacing: 1.5
        }
    }

    // --- Configuración inicial ----------------------------------------------------
    Component.onCompleted: {
        recalcularModo()
        gestorMapa.modoSinConexionCambiado.connect(recalcularModo)
    }
}