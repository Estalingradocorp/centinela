// ============================================================================
//  VentanaPrincipal: ventana raíz de Centinela.
//  Orquesta la pantalla de bienvenida, la barra superior, el conmutador de
//  vistas y la barra de estado inferior.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import "../QmlControls"
import "../FlyView"
import "../PlanView"
import "../Ajustes"
import "../Ayuda"

ApplicationWindow {
    id: ventana

    title: "Centinela"
    width: 1280
    height: 800
    minimumWidth: 1024
    minimumHeight: 640
    visible: true

    color: paletteEstalingrado.negroFondo

    // --- Control de vistas -------------------------------------------------
    property int vistaActiva: 0

    function cambiarVista(indice) {
        vistaActiva = indice
        pilaVistas.currentIndex = indice
    }

    // --- Estructura principal ----------------------------------------------
    Column {
        anchors.fill: parent
        spacing: 0

        BarraSuperior {
            id: barraSuperior
            width: parent.width
            vistaActiva: ventana.vistaActiva
            onVistaSolicitada: ventana.cambiarVista(indice)
        }

        StackLayout {
            id: pilaVistas
            width: parent.width
            height: parent.height - barraSuperior.height - barraEstado.height
            currentIndex: ventana.vistaActiva

            VistaVuelo { id: vistaVuelo }
            VistaPlan { id: vistaPlan }
            VistaAjustes { id: vistaAjustes }
            VistaAyuda { id: vistaAyuda }
        }

        BarraEstado {
            id: barraEstado
            width: parent.width
        }
    }

    // --- Pantalla de inicio (splash) ----------------------------------------
    SplashScreen {
        id: splash
        anchors.fill: parent
        z: 100
    }

    Component.onCompleted: {
        splash.iniciar()
        vistaVuelo.inicializarVista()
    }
}
