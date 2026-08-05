# Arquitectura de Centinela

Este documento describe el diseño modular de Centinela. La
arquitectura está inspirada en las buenas prácticas de los sistemas de
control de misiones modernos, pero implementada con una estructura propia
pensada para ser escalable y fácil de mantener.

## Principios de diseño

1. **Desacoplamiento por capas**: cada capa se comunica con las demás mediante
   interfaces y señales, no mediante dependencias directas.
2. **Singleton central (EstalingradoApp)**: orquesta los servicios del sistema
   y expone el acceso global mediante `estalingradoApp`.
3. **Modelo-Vista-Controller**: la lógica reside en C++ (modelos y
   controladores) y la presentación en QML (vistas) enlazada mediante
   propiedades y señales.
4. **Sistema de hechos**: cualquier valor configurable o telemétrico se modela
   como un `Hecho` con metadatos y notificaciones de cambio.
5. **Puntos de extensión**: para agregar funcionalidad nueva se añaden
   subclases o servicios nuevos sin modificar el resto del sistema.

## Flujo de datos de telemetría

```
[EnlaceInterfaz (UDP/TCP/Serial/Simulado)]
        │ bytes recibidos
        ▼
[ProtocoloMAVLink]  (sincronización de tramas y validación CRC)
        │ latidoRecibido / mensajeRecibido
        ▼
[GestorMultiVehiculo]  (creación/destrucción de Vehiculo por latido)
        │
        ▼
[Vehiculo]  (actualización de telemetría, parámetros y misión)
        │ Q_PROPERTY (posicion, rumbo, bateria, ...)
        ▼
[Vistas QML]  (enlazadas mediante bindings)
```

## Capas del sistema

### 1. Capa de comunicaciones (`src/Comms`)

- `EnlaceInterfaz`: clase abstracta de un enlace. Los enlaces concretos
  (`EnlaceUDP`, `EnlaceTCP`, `EnlaceSerial`, `EnlaceSimulado`) la implementan.
  Para añadir un transporte nuevo basta crear una subclase.
- `GestorEnlaces`: fachada que administra el ciclo de vida de los enlaces y
  canaliza todo el tráfico entrante al protocolo.
- `ProtocoloMAVLink`: analiza el flujo de bytes, valida tramas MAVLink v2/v1
  y despacha los mensajes mediante señales tipadas.
- `FabricaTramasMAVLink`: construye tramas de salida (telemetría simulada,
  comandos, misiones).

### 2. Sistema de hechos (`src/FactSystem`)

- `Hecho`: propiedad tipada observable con metadatos.
- `GrupoHechos`: agrupación de hechos expuesta a QML como modelo.
- `GestorParametros`: catálogo de parámetros del vehículo.

### 3. Vehículos (`src/Vehicle`)

- `Vehiculo`: representa un vehículo conectado; agrega telemetría, gestor de
  parámetros y gestor de misión.
- `GestorMultiVehiculo`: detecta vehículos por su latido y administra el
  vehículo activo.

### 4. Firmware (`src/FirmwarePlugin`)

- `PluginFirmware`: estrategia base por autopiloto.
- `FabricaPluginFirmware`: selecciona el plugin según el autopiloto del latido.
- `PluginGenerico`: plugin de reserva. Los plugins PX4/ArduPilot se añaden
  como nuevas subclases.

### 5. Misiones (`src/MissionManager`)

- `ItemMision`: elemento base del plan.
- `ItemMisionSimple`: waypoint o comando único.
- `ItemMisionComplejo`: patrón que genera varios puntos
  (`ItemRelevamiento`, `ItemAterrizaje`).
- `GestorMision`: controlador del plan, expuesto a QML como modelo.
- `ArbolComandosMision`: catálogo de comandos con metadatos en español.

### 6. Mapas (`src/Mapa` + `ui/FlyView`)

- `GestorMapaEstalingrado`: aísla la configuración del proveedor cartográfico,
  la caché y el modo sin conexión. Es el punto de extensión para proveedores
  propietarios.
- `MapaVuelo` (QML): componente de mapa que consume los servicios del gestor.

## Estructura de la interfaz

```
VentanaPrincipal.qml
 ├── SplashScreen.qml        (logotipo y bienvenida)
 ├── BarraSuperior.qml       (logotipo, navegación, estado)
 ├── StackLayout             (conmutador de vistas)
 │   ├── VistaVuelo.qml      (mapa en vivo + instrumentos + acciones)
 │   ├── VistaPlan.qml       (edición de plan de vuelo)
 │   ├── VistaAjustes.qml    (configuración)
 │   └── VistaAyuda.qml      (documentación de usuario)
 └── BarraEstado.qml         (estado del sistema)
```

Todos los controles reutilizables viven en `ui/QmlControls` y usan la paleta
`EstalingradoPalette`, de modo que la apariencia es consistente y centralizada.

## Cómo extender el sistema

| Necesidad                          | Acción                                                              |
|------------------------------------|---------------------------------------------------------------------|
| Nuevo transporte de enlace         | Crear subclase de `EnlaceInterfaz`                                  |
| Nuevo firmware / autopiloto        | Crear subclase de `PluginFirmware` y registrarla en la fábrica       |
| Nuevo tipo de elemento de misión   | Crear subclase de `ItemMisionComplejo` o `ItemMisionSimple`          |
| Nuevo proveedor cartográfico       | Extender `GestorMapaEstalingrado`                                    |
| Nuevo idioma                       | Añadir archivo `.qm` y activarlo en `EstalingradoApp`                |
| Nueva vista                        | Crear la vista en `ui/` y registrarla en `VentanaPrincipal`          |

---

**Estalingrado Corp.**
