// ============================================================================
//  SplashScreen: pantalla de bienvenida con el logotipo de Estalingrado Corp.
// ============================================================================

import QtQuick

Item {
    id: splash

    property bool visibleSplash: true
    property string mensajeCarga: "Inicializando..."

    signal finalizado

    opacity: 0

    function iniciar() {
        animacionEntrada.start()
        secuenciaFinal.start()
    }

    // Fondo con degradado negro/azul
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: paletteEstalingrado.negroFondo }
            GradientStop { position: 0.55; color: paletteEstalingrado.negroSuperficie }
            GradientStop { position: 1.0; color: paletteEstalingrado.azulOscuro }
        }
    }

    // Retícula técnica de fondo
    Repeater {
        model: 12
        Rectangle {
            x: index * (splash.width / 12)
            y: 0
            width: 1
            height: splash.height
            color: paletteEstalingrado.azulPrimario
            opacity: 0.04
        }
    }
    Repeater {
        model: 8
        Rectangle {
            y: index * (splash.height / 8)
            width: splash.width
            height: 1
            color: paletteEstalingrado.azulPrimario
            opacity: 0.04
        }
    }

    // Logotipo del producto
    Image {
        id: logotipo
        anchors.centerIn: parent
        source: "qrc:/imagenes/centinela_logo_completo.svg"
        sourceSize.width: Math.min(splash.width * 0.62, 560)
        sourceSize.height: Math.min(splash.height * 0.5, 324)
        fillMode: Image.PreserveAspectFit

        // Anillo de destello alrededor del emblema
        Rectangle {
            anchors.centerIn: parent
            width: parent.width * 0.62
            height: width
            radius: width / 2
            color: "transparent"
            border.color: paletteEstalingrado.cianAcento
            border.width: 2
            opacity: 0.0
        }
    }

    Text {
        id: textoMensaje
        anchors.bottom: parent.bottom
        anchors.bottomMargin: screenTools.escala(56)
        anchors.horizontalCenter: parent.horizontalCenter
        text: splash.mensajeCarga
        color: paletteEstalingrado.textoSecundario
        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.85
        font.letterSpacing: 1.5
    }

    // Línea de progreso
    Rectangle {
        id: barraProgreso
        anchors.bottom: parent.bottom
        anchors.bottomMargin: screenTools.escala(36)
        anchors.horizontalCenter: parent.horizontalCenter
        width: screenTools.escala(260)
        height: 2
        color: paletteEstalingrado.borde

        Rectangle {
            id: relleno
            width: parent.width * 0.35
            height: parent.height
            color: paletteEstalingrado.azulPrimario
            SequentialAnimation on x {
                running: splash.visibleSplash
                loops: Animation.Infinite
                NumberAnimation { to: barraProgreso.width - relleno.width; duration: 1100 }
                NumberAnimation { to: 0; duration: 1100 }
            }
        }
    }

    Text {
        anchors.top: barraProgreso.bottom
        anchors.topMargin: screenTools.escala(8)
        anchors.horizontalCenter: parent.horizontalCenter
        text: "Estalingrado Corp. — Tecnología e innovación"
        color: paletteEstalingrado.textoApagado
        font.pixelSize: screenTools.altoFuentePredeterminada() * 0.7
        font.capitalization: Font.AllUppercase
        font.letterSpacing: 2
    }

    // --- Animaciones ---------------------------------------------------------
    OpacityAnimator {
        id: animacionEntrada
        target: splash
        from: 0
        to: 1
        duration: 450
        easing.type: Easing.InOutQuad
    }

    SequentialAnimation {
        id: secuenciaFinal
        running: false
        PauseAnimation { duration: 1900 }
        ParallelAnimation {
            OpacityAnimator {
                target: splash
                to: 0
                duration: 500
                easing.type: Easing.InOutQuad
            }
            NumberAnimation {
                target: logotipo
                property: "scale"
                to: 0.96
                duration: 500
                easing.type: Easing.InOutQuad
            }
        }
        ScriptAction { script: { splash.visibleSplash = false; splash.finalizado() } }
    }
}
