# Centinela

**Software de estación de control de tierra de Estalingrado Corp.**

Centinela es una aplicación de escritorio original para conectar,
supervisar y controlar vehículos aéreos no tripulados y para diseñar planes de
vuelo. El proyecto está inspirado en las buenas prácticas arquitectónicas de
los sistemas de control de misiones (en particular en el flujo de trabajo de
QGroundControl), pero cuenta con identidad visual, experiencia de usuario y
código completamente propios.

- Interfaz minimalista, moderna y profesional con paleta **negro y azul**.
- **100% en español**: menús, botones, mensajes, ayuda y documentación.
- Arquitectura modular, escalable y fácil de mantener.

## Características

- Conexión de vehículos mediante protocolo MAVLink (enlaces UDP, TCP y puerto serie).
- Simulador de vehículo integrado para pruebas y demostraciones.
- Telemetría en vivo: posición, actitud, rumbo, altitud, velocidad y batería.
- Planificación de misiones: despegue, waypoints, relevamiento de área y aterrizaje.
- **Mapa funcional sin conexión**: si no hay internet, se muestra un mapa técnico
  con cuadrícula y coordenadas (vehículo y ruta incluidos) en lugar de un mapa en blanco.
- Pantalla de bienvenida con el logotipo de Centinela.
- Sistema de hechos (facts) para parametrización y configuración.

## Requisitos

- **Qt 6** (módulos Core, Gui, Qml, Quick, QuickControls2, Network,
  Positioning, Location, Sql, Svg y SerialPort).
- **CMake 3.16** o superior.
- Compilador compatible con **C++17**.

## Compilación

```bash
cmake -S . -B build
cmake --build build --config Release
```

El ejecutable se genera en `build/bin/centinela` (o `centinela.exe`
en Windows).

En Windows también puede usarse el script automatizado
[`construir.ps1`](construir.ps1), que instala Qt 6, MinGW, CMake y
Ninja por primera vez, configura el proyecto y empaqueta las
dependencias Qt junto al ejecutable:

```powershell
powershell -ExecutionPolicy Bypass -File construir.ps1
```

## Estructura del proyecto

```
├── CMakeLists.txt                 # Definición de la compilación (CMake)
├── estalingrado.qrc               # Recursos Qt (QML, logotipos)
├── src/                           # Núcleo C++
│   ├── main.cc                    # Punto de entrada
│   ├── EstalingradoApp.*          # Aplicación singleton y orquestación
│   ├── EstalingradoPalette.*      # Sistema de tema negro/azul
│   ├── ScreenTools.*              # Utilidades de escala de pantalla
│   ├── Comms/                     # Capa de comunicaciones
│   │   ├── EnlaceInterfaz.*       # Abstracción de enlace
│   │   ├── GestorEnlaces.*        # Fachada de enlaces
│   │   ├── ProtocoloMAVLink.*     # Protocolo de mensajes
│   │   ├── FabricaTramasMAVLink.* # Construcción de tramas
│   │   └── EnlaceUDP/TCP/Serial/Simulado.*
│   ├── FactSystem/                # Sistema de hechos y parámetros
│   ├── Vehicle/                   # Vehículo y gestión multi-vehículo
│   ├── FirmwarePlugin/            # Estrategias por firmware
│   ├── MissionManager/            # Planes de vuelo y misiones
│   └── Mapa/                      # Gestor de mapas y teselas
├── ui/                            # Interfaz QML
│   ├── principal/                 # Ventana principal, splash, barras
│   ├── FlyView/                   # Vista de vuelo
│   ├── PlanView/                  # Vista de plan de vuelo
│   ├── QmlControls/               # Controles propios
│   ├── Ajustes/                   # Configuración
│   └── Ayuda/                     # Documentación de usuario
├── resources/logo/                # Logotipos de Estalingrado Corp
├── translations/                  # Traducciones
└── docs/                          # Documentación
```

## Documentación

- [Arquitectura](docs/ARQUITECTURA.md) — diseño modular y flujo de datos.
- [Guía de usuario](docs/GUIA_USUARIO.md) — uso de la aplicación en español.

## Licencia

Copyright (c) 2026 Estalingrado Corp. Todos los derechos reservados.

Este software es **propiedad exclusiva de Estalingrado Corp.** y se
distribuye bajo una licencia propietaria. Queda prohibida la copia,
modificación, distribución o ingeniería inversa sin autorización por
escrito. Consulte el archivo [LICENSE](LICENSE) para conocer los
términos completos.

---

**Estalingrado Corp.** — Tecnología e innovación al servicio de la operación aérea.
· [estalingradocorp.qzz.io](https://estalingradocorp.com.ar/)
