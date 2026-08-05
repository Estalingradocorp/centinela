// ============================================================================
//  MapaSinConexion: mapa de trabajo sin necesidad de internet.
//
//  Dibuja una cuadrícula técnica con coordenadas sobre la que se proyectan el
//  vehículo y la ruta de la misión. Permite desplazarse (arrastrar) y hacer
//  zoom (rueda del ratón), por lo que la planificación y la supervisión siguen
//  siendo funcionales sin conexión a la red.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic

Item {
    id: mapaSin
    clip: true

    // --- API pública ---------------------------------------------------------
    property var vehiculo: null
    property var gestorMision: null
    property bool seguirVehiculo: false

    // Estado interno de la cámara.
    property real _latCentro: gestorMapa.posicionInicioProp.latitude
    property real _lonCentro: gestorMapa.posicionInicioProp.longitude
    property real _zoom: 15

    signal puntoAgregado(double latitud, double longitud)

    function reencuadrar() {
        if (vehiculo && vehiculo.posicion.isValid) {
            _latCentro = vehiculo.posicion.latitude
            _lonCentro = vehiculo.posicion.longitude
        } else {
            _latCentro = gestorMapa.posicionInicioProp.latitude
            _lonCentro = gestorMapa.posicionInicioProp.longitude
        }
        lienzo.requestPaint()
    }

    function gradosPorPixel() {
        return 360.0 / (256.0 * Math.pow(2, _zoom))
    }

    function proyectarLon(lon) {
        return width / 2 + (lon - _lonCentro) / gradosPorPixel()
    }

    function proyectarLat(lat) {
        return height / 2 - (lat - _latCentro) / gradosPorPixel()
    }

    function _formatearGrados(valor, paso) {
        var decimales = paso >= 1 ? 0 : paso >= 0.1 ? 1 : paso >= 0.01 ? 2
                        : paso >= 0.001 ? 3 : paso >= 0.0001 ? 4 : 5
        return valor.toFixed(decimales)
    }

    // --- Fondo oscuro --------------------------------------------------------
    Rectangle {
        anchors.fill: parent
        color: paletteEstalingrado.negroFondo
    }

    // --- Lienzo: cuadrícula, coordenadas y ruta ------------------------------
    Canvas {
        id: lienzo
        anchors.fill: parent

        onPaint: {
            var ctx = getContext("2d")
            ctx.reset()
            var ancho = width
            var alto = height
            var dpp = mapaSin.gradosPorPixel()

            // --- Cuadrícula ---
            var pasos = [10, 5, 2, 1, 0.5, 0.2, 0.1, 0.05, 0.02, 0.01,
                         0.005, 0.002, 0.001, 0.0005, 0.0002, 0.0001]
            var paso = pasos[0]
            for (var i = 0; i < pasos.length; ++i) {
                if (pasos[i] * dpp >= 60) {
                    paso = pasos[i]
                    break
                }
            }

            ctx.lineWidth = 1
            ctx.strokeStyle = paletteEstalingrado.conAlfa(paletteEstalingrado.azulPrimario, 0.12)
            ctx.fillStyle = paletteEstalingrado.textoApagado
            ctx.font = (screenTools.altoFuentePredeterminada() * 0.7) + "px Consolas, monospace"

            // Líneas de latitud (horizontales)
            var latInicio = Math.ceil((mapaSin._latCentro - alto * dpp / 2) / paso) * paso
            for (var lat = latInicio; lat <= mapaSin._latCentro + alto * dpp / 2; lat += paso) {
                var y = mapaSin.proyectarLat(lat)
                ctx.beginPath()
                ctx.moveTo(0, y)
                ctx.lineTo(ancho, y)
                ctx.stroke()
                var etiquetaLat = "  " + Math.abs(lat).toFixed(0) + "° " + (lat >= 0 ? "N" : "S")
                ctx.fillText(etiquetaLat, 6, y - 3)
            }

            // Líneas de longitud (verticales)
            var lonInicio = Math.ceil((mapaSin._lonCentro - ancho * dpp / 2) / paso) * paso
            for (var lon = lonInicio; lon <= mapaSin._lonCentro + ancho * dpp / 2; lon += paso) {
                var x = mapaSin.proyectarLon(lon)
                ctx.beginPath()
                ctx.moveTo(x, 0)
                ctx.lineTo(x, alto)
                ctx.stroke()
                var etiquetaLon = Math.abs(lon).toFixed(0) + "° " + (lon >= 0 ? "E" : "O") + "  "
                ctx.fillText(etiquetaLon, x + 4, alto - 6)
            }

            // --- Ruta de la misión ---
            if (mapaSin.gestorMision && mapaSin.gestorMision.cantidadItems() > 0) {
                ctx.lineWidth = 3
                ctx.strokeStyle = paletteEstalingrado.cianAcento
                ctx.globalAlpha = 0.9
                ctx.beginPath()
                var comenzado = false
                for (var j = 0; j < mapaSin.gestorMision.cantidadItems(); ++j) {
                    var coord = mapaSin.gestorMision.data(mapaSin.gestorMision.index(j, 0), Qt.UserRole + 3)
                    if (coord === undefined || coord === null || !coord.isValid)
                        continue
                    var px = mapaSin.proyectarLon(coord.longitude)
                    var py = mapaSin.proyectarLat(coord.latitude)
                    if (px < -50 || px > ancho + 50 || py < -50 || py > alto + 50)
                        continue
                    if (!comenzado) {
                        ctx.moveTo(px, py)
                        comenzado = true
                    } else {
                        ctx.lineTo(px, py)
                    }
                }
                ctx.stroke()
                ctx.globalAlpha = 1
            }

            // --- Marcas de los puntos de la misión ---
            if (mapaSin.gestorMision) {
                ctx.fillStyle = paletteEstalingrado.azulPrimario
                for (var k = 0; k < mapaSin.gestorMision.cantidadItems(); ++k) {
                    var c = mapaSin.gestorMision.data(mapaSin.gestorMision.index(k, 0), Qt.UserRole + 3)
                    if (c === undefined || c === null || !c.isValid)
                        continue
                    var mx = mapaSin.proyectarLon(c.longitude)
                    var my = mapaSin.proyectarLat(c.latitude)
                    ctx.beginPath()
                    ctx.arc(mx, my, 4, 0, Math.PI * 2)
                    ctx.fill()
                }
            }

            // --- Cruz central de referencia ---
            ctx.lineWidth = 1
            ctx.strokeStyle = paletteEstalingrado.conAlfa(paletteEstalingrado.cianAcento, 0.5)
            ctx.beginPath()
            ctx.moveTo(ancho / 2, alto / 2 - 10)
            ctx.lineTo(ancho / 2, alto / 2 + 10)
            ctx.moveTo(ancho / 2 - 10, alto / 2)
            ctx.lineTo(ancho / 2 + 10, alto / 2)
            ctx.stroke()
        }

        onWidthChanged: requestPaint()
        onHeightChanged: requestPaint()

        // --- Interacción: desplazamiento y zoom ---
        MouseArea {
            anchors.fill: parent
            acceptedButtons: Qt.LeftButton | Qt.RightButton
            property real ultimoX
            property real ultimoY
            property bool arrastrando: false

            onPressed: {
                arrastrando = true
                ultimoX = mouse.x
                ultimoY = mouse.y
                mapaSin.seguirVehiculo = false
            }
            onPositionChanged: {
                if (!arrastrando)
                    return
                var dpp = mapaSin.gradosPorPixel()
                mapaSin._lonCentro -= (mouse.x - ultimoX) * dpp
                mapaSin._latCentro += (mouse.y - ultimoY) * dpp
                ultimoX = mouse.x
                ultimoY = mouse.y
                lienzo.requestPaint()
            }
            onReleased: arrastrando = false
            onWheel: {
                var factor = wheel.angleDelta.y > 0 ? 1.25 : 0.8
                mapaSin._zoom = Math.max(4, Math.min(19, mapaSin._zoom * factor))
                lienzo.requestPaint()
                wheel.accepted = true
            }
        }
    }

    // --- Marcador del vehículo -----------------------------------------------
    Item {
        id: marcador
        width: screenTools.escala(42)
        height: screenTools.escala(42)
        visible: mapaSin.vehiculo !== null && mapaSin.vehiculo.posicion.isValid

        x: visible ? mapaSin.proyectarLon(mapaSin.vehiculo.posicion.longitude) - width / 2 : 0
        y: visible ? mapaSin.proyectarLat(mapaSin.vehiculo.posicion.latitude) - height / 2 : 0

        rotation: mapaSin.vehiculo ? mapaSin.vehiculo.rumbo : 0
        transformOrigin: Item.Center

        Rectangle {
            anchors.fill: parent
            radius: width / 2
            color: paletteEstalingrado.conAlfa(paletteEstalingrado.azulPrimario, 0.25)
            border.color: paletteEstalingrado.azulPrimario
            border.width: 2
        }
        Rectangle {
            anchors.centerIn: parent
            width: parent.width * 0.5
            height: parent.height * 0.5
            radius: width / 2
            color: paletteEstalingrado.cianAcento
        }
        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            y: -4
            width: 4
            height: screenTools.escala(12)
            color: paletteEstalingrado.textoPrincipal
        }
    }

    // --- Seguimiento del vehículo ----------------------------------------------
    onVehiculoChanged: {
        if (mapaSin.seguirVehiculo) {
            reencuadrar()
        }
    }

    Connections {
        target: gestorVehiculos
        function onVehiculoActivoCambiado() {
            if (mapaSin.seguirVehiculo) {
                mapaSin.reencuadrar()
            }
        }
    }
}
