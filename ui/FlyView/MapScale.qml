// ============================================================================
//  MapScale: escala gráfica del mapa en metros/kilómetros.
// ============================================================================

import QtQuick
import QtLocation
import QtPositioning

Rectangle {
    id: control

    property var mapa: parent
    property real anchoBarra: screenTools.escala(120)
    property real altoBarra: screenTools.escala(16)

    width: anchoBarra
    height: altoBarra + screenTools.escala(18)
    radius: screenTools.escala(3)
    color: paletteEstalingrado.conAlfa(paletteEstalingrado.negroFondo, 0.65)
    border.color: paletteEstalingrado.borde
    border.width: 1

    function metrosPorPixel() {
        if (!mapa) return 1
        var coord = mapa.toCoordinate(Qt.point(mapa.width / 2, mapa.height / 2))
        var proyeccion = {
            latitud: coord.latitude,
            cosLat: Math.cos(coord.latitude * Math.PI / 180)
        }
        // Resolución aproximada por nivel de zoom en el ecuador.
        var resolucionBase = 156543.03392
        return resolucionBase * Math.cos(coord.latitude * Math.PI / 180) / Math.pow(2, mapa.zoomLevel)
    }

    property real metrosBarra: {
        var mpp = metrosPorPixel()
        var objetivo = anchoBarra * mpp
        var factor = Math.pow(10, Math.floor(Math.log(objetivo) / Math.LN10))
        var pasos = [1, 2, 5, 10]
        var multiplicador = pasos[0]
        for (var i = 0; i < pasos.length; ++i) {
            if (pasos[i] * factor * 0.9 <= objetivo) multiplicador = pasos[i]
        }
        return multiplicador * factor
    }

    property real anchoReal: anchoBarra * (metrosBarra / (anchoBarra * metrosPorPixel()))

    property string textoEscala: {
        if (metrosBarra >= 1000) return (metrosBarra / 1000).toFixed(metrosBarra >= 10000 ? 0 : 1) + " km"
        return metrosBarra.toFixed(0) + " m"
    }

    Text {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        horizontalAlignment: Text.AlignHCenter
        text: control.textoEscala
        color: paletteEstalingrado.textoPrincipal
        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.72
    }

    Rectangle {
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        width: control.anchoReal
        height: control.altoBarra * 0.5
        color: paletteEstalingrado.conAlfa(paletteEstalingrado.azulPrimario, 0.9)

        Rectangle {
            width: parent.width
            height: 2
            anchors.top: parent.bottom
            color: paletteEstalingrado.azulPrimario
        }
    }
}
