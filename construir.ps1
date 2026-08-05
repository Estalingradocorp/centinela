# ============================================================================
#  construir.ps1 — Compilación automática de Centinela.
#
#  Instala (una sola vez) Qt 6, MinGW, CMake y Ninja mediante aqtinstall,
#  configura el proyecto y genera el ejecutable en build\bin\centinela.exe.
#
#  Requisitos previos: Python 3.8+ (con pip) y conexión a internet.
#
#  Uso:
#     powershell -ExecutionPolicy Bypass -File construir.ps1
# ============================================================================

$ErrorActionPreference = "Stop"

# --- Configuración de versiones ---------------------------------------------
$QtVersion     = "6.8.3"          # versión de Qt (LTS)
$QtArch        = "win64_mingw"    # kit MinGW de 64 bits
# Nota: en Qt 6.8, Qt Quick Controls 2 y Qt SVG ya están incluidos en la
# base (qtbase). Solo se instalan los módulos adicionales requeridos.
$QtModulos     = "qtlocation qtpositioning qtserialport"
$DirQt         = "C:\Qt"
$DirInstalacion = Join-Path $DirQt "$QtVersion\mingw_64"
$DirMingw      = Join-Path $DirQt "Tools\mingw1310_64"
$DirCmake      = Join-Path $DirQt "Tools\CMake_64\bin"
$DirNinja      = Join-Path $DirQt "Tools\Ninja"
$RaizProyecto  = $PSScriptRoot

# El compilador MinGW necesita su carpeta bin en el PATH para localizar sus
# bibliotecas de ejecución (libstdc++, libgcc, libwinpthread).
$env:PATH = (Join-Path $DirMingw "bin") + ";" + $env:PATH

Write-Host ""
Write-Host "=== Centinela — Compilación ===" -ForegroundColor Cyan
Write-Host "Raíz del proyecto: $RaizProyecto"
Write-Host ""

# --- 1. Instalar Qt, MinGW, CMake y Ninja (si no existen) -------------------
if (Test-Path (Join-Path $DirInstalacion "bin\qmake6.exe")) {
    Write-Host "[1/4] Qt ya instalado en $DirInstalacion" -ForegroundColor Green
} else {
    Write-Host "[1/4] Instalando aqtinstall (gestor de Qt)..." -ForegroundColor Yellow
    python -m pip install --upgrade pip aqtinstall

    Write-Host "      Descargando Qt $QtVersion ($QtArch) con módulos..." -ForegroundColor Yellow
    python -m aqt install-qt windows desktop $QtVersion $QtArch `
        -m @($QtModulos.Split(' ')) -O $DirQt

    Write-Host "      Instalando MinGW 13.1.0..." -ForegroundColor Yellow
    python -m aqt install-tool windows desktop tools_mingw1310 `
        qt.tools.win64_mingw1310 -O $DirQt

    Write-Host "      Instalando CMake..." -ForegroundColor Yellow
    python -m aqt install-tool windows desktop tools_cmake qt.tools.cmake -O $DirQt

    Write-Host "      Instalando Ninja..." -ForegroundColor Yellow
    python -m aqt install-tool windows desktop tools_ninja qt.tools.ninja -O $DirQt
}

# --- 2. Configurar el proyecto con CMake --------------------------------------
$cmake = Get-ChildItem $DirCmake -Filter "cmake.exe" -Recurse | Select-Object -First 1
if (-not $cmake) {
    Write-Host "ERROR: no se encontró cmake.exe en $DirCmake" -ForegroundColor Red
    exit 1
}
$gcc = Join-Path $DirMingw "bin\gcc.exe"
$gxx = Join-Path $DirMingw "bin\g++.exe"
if (-not (Test-Path $gcc)) {
    Write-Host "ERROR: no se encontró gcc en $DirMingw" -ForegroundColor Red
    exit 1
}

$buildDir = Join-Path $RaizProyecto "build"

# Se limpia cualquier caché de CMake previa para evitar estados corruptos.
if (Test-Path $buildDir) {
    Write-Host "      Limpiando carpeta build anterior..." -ForegroundColor Yellow
    Remove-Item -LiteralPath $buildDir -Recurse -Force
}

Write-Host "[2/4] Configurando el proyecto en $buildDir ..." -ForegroundColor Yellow

& $cmake.FullName -S $RaizProyecto -B $buildDir -G Ninja `
    -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_PREFIX_PATH="$DirInstalacion" `
    -DCMAKE_C_COMPILER="$gcc" `
    -DCMAKE_CXX_COMPILER="$gxx" `
    -DCMAKE_MAKE_PROGRAM="$(Join-Path $DirNinja 'ninja.exe')"

if ($LASTEXITCODE -ne 0) { Write-Host "ERROR al configurar CMake" -ForegroundColor Red; exit 1 }

# --- 3. Compilar --------------------------------------------------------------
Write-Host "[3/4] Compilando..." -ForegroundColor Yellow
& $cmake.FullName --build $buildDir
if ($LASTEXITCODE -ne 0) { Write-Host "ERROR durante la compilación" -ForegroundColor Red; exit 1 }

# --- 4. Preparar la aplicación ejecutable --------------------------------------
$exe = Join-Path $buildDir "bin\centinela.exe"
$windeployqt = Join-Path $DirInstalacion "bin\windeployqt.exe"
if (-not (Test-Path $exe)) {
    Write-Host "ERROR: no se generó $exe" -ForegroundColor Red
    exit 1
}

Write-Host "[4/4] Empaquetando dependencias Qt junto al ejecutable..." -ForegroundColor Yellow
if (Test-Path $windeployqt) {
    # --qmldir es imprescindible: copia los módulos QML (QtQuick.Controls,
    # QtQuick.Layouts, QtLocation, QtPositioning) requeridos por la interfaz.
    & $windeployqt --qmldir "$RaizProyecto\ui" $exe
} else {
    Write-Host "      (windeployqt no disponible; se usará la ruta Qt del sistema)"
}

Write-Host ""
Write-Host "=== Compilación finalizada ===" -ForegroundColor Green
Write-Host "Ejecutable: $exe"
Write-Host ""
Write-Host "Para abrir el programa:"
Write-Host "   $exe"
Write-Host ""
Write-Host "Pruébalo: en la vista Vuelo pulsa 'Conectar simulación' y en la"
Write-Host "vista Plan de vuelo pulsa 'Plan de ejemplo'."
