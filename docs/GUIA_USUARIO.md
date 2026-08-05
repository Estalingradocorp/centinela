# Guía de usuario de Centinela

Bienvenido a **Centinela**, la estación de control de tierra de
Estalingrado Corp. Esta guía le explica cómo usar la aplicación paso a paso.

## Contenido

1. [Primeros pasos](#primeros-pasos)
2. [Vista de vuelo](#vista-de-vuelo)
3. [Vista de plan de vuelo](#vista-de-plan-de-vuelo)
4. [Ajustes](#ajustes)
5. [Ayuda](#ayuda)
6. [Solución de problemas](#solución-de-problemas)

---

## Primeros pasos

Al iniciar Centinela aparece la **pantalla de bienvenida** con el
logotipo de la corporación. Tras unos instantes se muestra la interfaz
principal.

En la parte superior se encuentran:

- **Logotipo**: identidad de Estalingrado Corp.
- **Navegación**: botones para cambiar entre las vistas Vuelo, Plan de vuelo,
  Ajustes y Ayuda.
- **Estado del sistema** (derecha): indica si hay enlaces conectados y el
  vehículo activo.

### Probar la aplicación sin vehículo real

1. Vaya a la vista **Vuelo**.
2. Pulse el botón **«Conectar simulación»**.
3. Aparecerá un vehículo virtual con telemetría en vivo (posición, rumbo,
   altitud y batería).
4. Para detenerla, pulse **«Detener simulación»**.

---

## Vista de vuelo

La vista de vuelo muestra el **mapa en vivo** con la posición del vehículo y,
a la derecha, el **panel de instrumentos**:

- **Horizonte artificial**: actitud del vehículo (cabeceo y alabeo).
- **Rumbo**: dirección de desplazamiento en grados.
- **Altitud**, **velocidad**, **batería** y **voltaje**.
- **Resumen de la misión**: puntos y distancia estimada.

En la **barra de acciones** inferior:

| Botón       | Descripción                                     |
|-------------|-------------------------------------------------|
| Armar       | Prepara el vehículo para el vuelo.              |
| Despegar    | Inicia el despegue automático.                  |
| Aterrizar   | Inicia el aterrizaje automático.                |
| RTL         | Ordena el regreso al punto de inicio.           |

El botón **«Seguir vehículo»** (sobre el mapa) centra la vista en la posición
actual del vehículo.

---

## Vista de plan de vuelo

Esta vista permite **diseñar misiones** antes de ejecutarlas.

### Elementos de la pantalla

- **Izquierda**: lista de elementos del plan.
- **Centro**: mapa de edición.
- **Derecha**: detalles del elemento seleccionado.
- **Inferior**: resumen del plan (elementos, comandos y distancia).

### Crear un plan

1. Pulse **«Plan de ejemplo»** para cargar una misión de demostración con
   despegue, waypoints, relevamiento y aterrizaje.
2. Use **«Agregar waypoint»** para añadir puntos al plan.
3. Use **«Agregar relevamiento»** para generar pasadas paralelas sobre un área.
4. Seleccione un elemento en la lista y pulse **«Eliminar elemento»** para
   quitarlo.
5. **«Limpiar plan»** elimina todos los elementos.

Los elementos complejos (relevamiento y aterrizaje) se muestran con un
indicador **P** y expanden su secuencia de comandos automáticamente.

---

## Ajustes

En la vista **Ajustes** se configura la aplicación:

- **Mapas**: elija el tipo de mapa base (Ortofoto, Calles o Híbrido) y active
  el **modo sin conexión** para usar únicamente la caché de teselas.
- **Idioma**: Centinela está completamente traducido al español.
- **Acerca de**: información de la versión y la corporación.

Los cambios se guardan automáticamente.

---

## Ayuda

La vista **Ayuda** contiene la documentación completa de la aplicación,
incluida esta guía, organizada por temas.

---

## Solución de problemas

| Problema                               | Solución                                                           |
|----------------------------------------|--------------------------------------------------------------------|
| No aparece ningún vehículo             | Conecte el enlace adecuado o use «Conectar simulación».            |
| El mapa no carga                       | Verifique la conexión a internet o active la caché en Ajustes.     |
| La telemetría no se actualiza          | Compruebe que el enlace esté conectado (indicador verde).          |
| El puerto serie no se abre             | Compruebe que el puerto no lo use otra aplicación.                 |

---

**Estalingrado Corp.** — Tecnología e innovación al servicio de la operación aérea.
