@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

:: Default configuration
set "CONFIG=Release"
set "RUN_TESTS=0"

:: Parse arguments
if "%~1"=="" goto :skip_args
if /I "%~1"=="d" set "CONFIG=Debug" & goto :skip_args
if /I "%~1"=="Debug" set "CONFIG=Debug" & goto :skip_args
if /I "%~1"=="r" set "CONFIG=Release" & goto :skip_args
if /I "%~1"=="Release" set "CONFIG=Release" & goto :skip_args
:skip_args

if "%~2"=="-run" set "RUN_TESTS=1"

:: Set build directory to match vcpkg structure
set "BUILD_DIR=build_conan\x64-%CONFIG%"

echo ========================================
echo Building snp_core with Conan
echo Configuration: %CONFIG%
echo Build Directory: %BUILD_DIR%
echo ========================================
echo.

:: Check if conan is installed
where conan >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo Error: Conan not found in PATH
    echo Please install Conan: pip install conan
    exit /b 1
)

:: Check if cmake is installed
where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo Error: CMake not found in PATH
    echo Please install CMake or run from Visual Studio Developer Command Prompt
    exit /b 1
)

:: Detect Conan version
for /f "tokens=*" %%a in ('conan --version 2^>^&1') do set "CONAN_VERSION_RAW=%%a"
echo Found: %CONAN_VERSION_RAW%
echo.

:: Extract version number (e.g., "Conan version 2.0.5" -> "2.0.5")
set "CONAN_VERSION="
for /f "tokens=3" %%v in ("%CONAN_VERSION_RAW%") do set "CONAN_VERSION=%%v"

:: Extract major version
set "CONAN_MAJOR_VERSION="
for /f "tokens=1 delims=." %%m in ("%CONAN_VERSION%") do set "CONAN_MAJOR_VERSION=%%m"

echo Parsed version: %CONAN_VERSION%, Major: %CONAN_MAJOR_VERSION%

:: Create build directory
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

:: Detect or create profile
set "CONAN_PROFILE="
conan profile path default >nul 2>nul
if %ERRORLEVEL%==0 (
    set "CONAN_PROFILE=--profile=default"
    echo Using profile: default
) else (
    echo No default profile found. Creating one...
    conan profile detect --force
    :: Check if profile was created (conan detect may return warnings but still succeed)
    conan profile path default >nul 2>nul
    if %ERRORLEVEL% neq 0 (
        echo Error: Failed to create default profile
        exit /b 1
    )
    set "CONAN_PROFILE=--profile=default"
    echo Created and using profile: default
)

:: Install dependencies
echo.
echo [1/4] Installing dependencies with Conan...
echo ----------------------------------------

:: Use appropriate syntax for Conan version
if "%CONAN_MAJOR_VERSION%"=="2" (
    echo Detected Conan 2.x
    conan install . !CONAN_PROFILE! --build=missing -s build_type=%CONFIG% --output-folder="%BUILD_DIR%"
) else (
    echo Detected Conan 1.x
    conan install . !CONAN_PROFILE! --build=missing -s build_type=%CONFIG% --install-folder="%BUILD_DIR%"
)

if %ERRORLEVEL% neq 0 (
    echo Error: Failed to install dependencies
    exit /b 1
)

:: Configure with CMake
echo.
echo [2/4] Configuring with CMake...
echo ----------------------------------------

cd %BUILD_DIR%

:: Check for CMakePresets.json (Conan 2.x) or use direct CMake
if exist "CMakePresets.json" (
    echo Using CMakePresets from Conan
    cmake --preset conan-default ..\..
    if %ERRORLEVEL% neq 0 (
        :: Try conan-release or conan-debug preset
        if /I "%CONFIG%"=="Release" (
            cmake --preset conan-release ..\..
        ) else (
            cmake --preset conan-debug ..\..
        )
    )
) else (
    echo Using direct CMake configuration
    cmake ..\.. -G "Ninja" ^
        -DCMAKE_BUILD_TYPE=%CONFIG% ^
        -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake ^
        -DCMAKE_INSTALL_PREFIX=install
)

if %ERRORLEVEL% neq 0 (
    echo Error: CMake configuration failed
    cd ..\..
    exit /b 1
)

:: Build
echo.
echo [3/4] Building project...
echo ----------------------------------------

cmake --build . --config %CONFIG%
if %ERRORLEVEL% neq 0 (
    echo Error: Build failed
    cd ..\..
    exit /b 1
)

cd ..\..

:: Run tests if requested
if %RUN_TESTS%==1 (
    echo.
    echo [4/4] Running tests...
    echo ----------------------------------------
    cd %BUILD_DIR%
    ctest --output-on-failure --build-config %CONFIG%
    set "TEST_RESULT=%ERRORLEVEL%"
    cd ..\..
    
    if %TEST_RESULT% neq 0 (
        echo.
        echo Some tests failed!
    ) else (
        echo.
        echo All tests passed!
    )
) else (
    echo.
    echo [4/4] Skipping tests (use -run to execute)
)

echo.
echo ========================================
echo Build completed successfully!
echo Configuration: %CONFIG%
echo Output: %BUILD_DIR%/
echo ========================================
echo.
echo To run tests: build_conan.bat %CONFIG% -run

endlocal
