// ============================================================================
//  VistaAyuda: documentación de usuario de Centinela.
//  Todo el contenido está en español.
// ============================================================================

import QtQuick
import QtQuick.Controls.Basic
import "../QmlControls"

Item {
    id: vista

    Flickable {
        anchors.fill: parent
        contentHeight: columnaAyuda.height + screenTools.escala(40)
        clip: true

        Column {
            id: columnaAyuda
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: screenTools.escala(24)
            spacing: screenTools.escala(18)

            // --- Encabezado -------------------------------------------------
            Text {
                text: "Ayuda"
                color: paletteEstalingrado.textoPrincipal
                font.pixelSize: screenTools.altoFuentePredeterminada() * 1.8
                font.weight: Font.Light
            }
            Image {
                source: "qrc:/imagenes/centinela_logo.svg"
                sourceSize.width: screenTools.escala(64)
                sourceSize.height: screenTools.escala(64)
            }

            SeccionAyuda {
                titulo: "¿Qué es Centinela?"
                parrafos: [
                    "Centinela es la estación de control de tierra de Estalingrado Corp. Permite conectar, supervisar y controlar vehículos aéreos no tripulados, así como diseñar y ejecutar planes de vuelo desde una interfaz moderna, minimalista y profesional.",
                    "La aplicación ha sido desarrollada con una identidad visual propia, en la que predomina una paleta de colores negro y azul que transmite la imagen de una empresa de tecnología e innovación."
                ]
            }

            SeccionAyuda {
                titulo: "Primeros pasos"
                parrafos: [
                    "1. En la vista de Vuelo, pulsa el botón «Conectar simulación» para crear un vehículo virtual y ver la telemetría en acción.",
                    "2. En la vista de Plan de vuelo, pulsa «Plan de ejemplo» para cargar una misión de demostración con despegue, waypoints, relevamiento y aterrizaje.",
                    "3. Haz clic sobre el mapa para agregar waypoints manualmente al plan."
                ]
            }

            SeccionAyuda {
                titulo: "Conexión de vehículos"
                parrafos: [
                    "Los vehículos se comunican mediante el protocolo MAVLink a través de enlaces UDP, TCP o puerto serie.",
                    "Cuando un vehículo envía su latido (heartbeat), Centinela lo detecta automáticamente y lo agrega a la lista de vehículos. El estado de la conexión se muestra en la barra superior.",
                    "Puedes seleccionar el vehículo activo y ejecutar comandos como Armar, Despegar, Aterrizar o Retorno (RTL)."
                ]
            }

            SeccionAyuda {
                titulo: "Planificación de misiones"
                parrafos: [
                    "La vista de Plan de vuelo permite crear y editar misiones: despegues, waypoints, cambios de velocidad, relevamientos de área y patrones de aterrizaje.",
                    "Los elementos complejos (como el relevamiento) generan automáticamente una cuadrícula de pasadas en paralelo dentro del área seleccionada.",
                    "La barra inferior muestra el número de elementos, los comandos generados y la distancia estimada del plan."
                ]
            }

            SeccionAyuda {
                titulo: "Configuración"
                parrafos: [
                    "En la vista de Ajustes puedes elegir el tipo de mapa base (ortofoto, calles o híbrido) y activar el modo sin conexión.",
                    "Toda la interfaz está en español; no es necesaria configuración adicional de idioma."
                ]
            }

            SeccionAyuda {
                titulo: "Acerca de esta versión"
                parrafos: [
                    "Versión 1.0.0 de Centinela, desarrollado por Estalingrado Corp.",
                    "© Estalingrado Corp. — Todos los derechos reservados."
                ]
            }
        }
    }
}
