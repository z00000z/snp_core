@echo off
chcp 65001 >nul
setlocal EnableDelayedExpansion

REM Build script for btd-snp project
REM Usage: build.bat [Debug|Release] [-run] [-install]

set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Release"
if "%CONFIG%"=="-run" set "CONFIG=Release"
if "%CONFIG%"=="-install" set "CONFIG=Release"

set "TARGET=snp_core"
set "BUILD_DIR=build\x64-%CONFIG%"
REM Match Visual Studio CMakeSettings.json installRoot path
set "INSTALL_DIR=build\install\x64-%CONFIG%"
set "CMAKE_INSTALL_PREFIX=%INSTALL_DIR%"
set "DO_RUN=0"
set "DO_INSTALL=0"

REM Parse arguments
:parse_args
shift
if "%~1"=="" goto :done_parse
if /I "%~1"=="-run" set "DO_RUN=1"
if /I "%~1"=="-install" set "DO_INSTALL=1"
if /I "%~1"=="/run" set "DO_RUN=1"
if /I "%~1"=="/install" set "DO_INSTALL=1"
goto :parse_args
:done_parse

echo ========================================
echo Building %TARGET% in %CONFIG% mode
echo ========================================

REM Find Visual Studio
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo ERROR: Visual Studio not found
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
    set "VS_PATH=%%i"
)

if not defined VS_PATH (
    echo ERROR: Visual Studio with C++ tools not found
    exit /b 1
)

echo Found Visual Studio: %VS_PATH%

REM Setup MSVC environment
call "%VS_PATH%\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul

if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

REM Configure with CMake if needed
if not exist "%BUILD_DIR%\CMakeCache.txt" (
    echo.
    echo Configuring with CMake...
    cmake -S . -B "%BUILD_DIR%" -G Ninja ^
        -DCMAKE_BUILD_TYPE=%CONFIG% ^
        -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake ^
        -DCMAKE_INSTALL_PREFIX=%CMAKE_INSTALL_PREFIX% ^
        -DSNP_CORE_BUILD_QA_TESTS=OFF ^
        -DSNP_CORE_WIN32_DPI_AWARE=ON
    
    if errorlevel 1 (
        echo ERROR: CMake configuration failed
        exit /b 1
    )
)

REM Build
echo.
echo Building...
cmake --build "%BUILD_DIR%" --config %CONFIG% --target %TARGET% -v

if errorlevel 1 (
    echo ERROR: Build failed
    exit /b 1
)

echo.
echo ========================================
echo Build completed successfully!
echo DLL: %BUILD_DIR%\bin\snp_core.dll
echo Import Lib: %BUILD_DIR%\lib64\snp_core.lib
echo Test EXE: %BUILD_DIR%\bin\snp_core_test.exe
echo ========================================

REM Install if requested
if "%DO_INSTALL%"=="1" (
    echo.
    echo Installing to %INSTALL_DIR%...
    cmake --build "%BUILD_DIR%" --config %CONFIG% --target install
    
    if errorlevel 1 (
        echo ERROR: Installation failed
        exit /b 1
    )
    echo Installation completed!
)

REM Run if requested
if "%DO_RUN%"=="1" (
    if "%DO_INSTALL%"=="1" (
        set "EXE_PATH=%INSTALL_DIR%\bin\%TARGET%.exe"
    ) else (
        set "EXE_PATH=%BUILD_DIR%\%TARGET%.exe"
    )
    
    echo.
    echo Running !EXE_PATH!...
    !EXE_PATH!
)
