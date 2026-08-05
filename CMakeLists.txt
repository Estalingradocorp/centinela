cmake_minimum_required(VERSION 3.16)

# ============================================================================
#  Centinela
#  Software de estación de control de tierra de Estalingrado Corp.
#
#  Proyecto modular inspirado en las buenas prácticas arquitectónicas de
#  sistemas de control de misiones, con identidad propia y 100% en español.
# ============================================================================

project(EstalingradoControl
    VERSION 1.0.0
    DESCRIPTION "Centinela - Estación de control de vehículos aéreos no tripulados"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# --- Habilitar uso de módulos privados de Qt Location (opcional) -----------
option(ESTALINGRADO_CON_UBICACION_PRIVADA "Compilar el plugin de mapas con caché de teselas propia" OFF)

# --- Recopilación de dependencias Qt 6 ------------------------------------
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
    QuickControls2
    Network
    Positioning
    Location
    Sql
    Svg
    SerialPort
)

# --- Configuración de salidas ----------------------------------------------
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# --- Reunir todas las fuentes C++ ------------------------------------------
file(GLOB_RECURSE ESTALINGRADO_CPP
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc")

file(GLOB ESTALINGRADO_HPP
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp")

# --- Recursos (QML, imágenes, traducciones) --------------------------------
set(ESTALINGRADO_QRC "${CMAKE_CURRENT_SOURCE_DIR}/estalingrado.qrc")
set(ESTALINGRADO_QML_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ui")

# --- Biblioteca de aplicación (núcleo + lógica) ----------------------------
add_library(estalingrado_nucleo STATIC
    ${ESTALINGRADO_CPP}
    ${ESTALINGRADO_HPP}
)

target_include_directories(estalingrado_nucleo PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/ui"
)

target_compile_definitions(estalingrado_nucleo PUBLIC
    ESTALINGRADO_VERSION="${PROJECT_VERSION}"
    ESTALINGRADO_QML_DIR="${ESTALINGRADO_QML_DIR}"
)

if(WIN32)
    target_compile_definitions(estalingrado_nucleo PUBLIC _CRT_SECURE_NO_WARNINGS)
endif()

target_link_libraries(estalingrado_nucleo PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Network
    Qt6::Positioning
    Qt6::Location
    Qt6::Sql
    Qt6::Svg
    Qt6::SerialPort
)

# --- Ejecutable principal ---------------------------------------------------
# Los recursos Qt (QML e imágenes) se compilan junto al ejecutable para
# garantizar que el enlazador no descarte los objetos de recursos.
add_executable(centinela
    src/main.cc
    ${ESTALINGRADO_QRC}
    app.rc
)

target_link_libraries(centinela PRIVATE estalingrado_nucleo)

# --- Instalación ------------------------------------------------------------
install(TARGETS centinela
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)
