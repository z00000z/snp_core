@echo off
chcp 65001 >nul
setlocal EnableDelayedExpansion

REM Run script for snp_core project
REM Usage: run.bat [Debug|Release|d|r]
REM   d or Debug  - Debug configuration
REM   r or Release - Release configuration (default)

set "CONFIG=%~1"

REM Default to Release
if "%CONFIG%"=="" set "CONFIG=Release"

REM Handle abbreviations
if /I "%CONFIG%"=="d" set "CONFIG=Debug"
if /I "%CONFIG%"=="r" set "CONFIG=Release"

REM Validate configuration
if /I not "%CONFIG%"=="Debug" if /I not "%CONFIG%"=="Release" (
    echo ERROR: Invalid configuration "%CONFIG%"
    echo Usage: run.bat [Debug^|Release^|d^|r]
    exit /b 1
)

set "BUILD_DIR=build\x64-%CONFIG%"
set "TEST_EXE=%BUILD_DIR%\bin\snp_core_test.exe"

echo ========================================
echo Building and Running snp_core tests
echo Configuration: %CONFIG%
echo ========================================

REM Step 1: Build the project
echo.
echo [1/2] Building project...
call build.bat %CONFIG%

if errorlevel 1 (
    echo ERROR: Build failed
    exit /b 1
)

REM Step 2: Check if test executable exists
if not exist "%TEST_EXE%" (
    echo ERROR: Test executable not found: %TEST_EXE%
    exit /b 1
)

REM Step 3: Run tests
echo.
echo [2/2] Running tests...
echo ========================================
"%TEST_EXE%"

set "TEST_RESULT=%errorlevel%"

echo.
echo ========================================
if %TEST_RESULT%==0 (
    echo All tests passed!
) else (
    echo Tests failed with exit code: %TEST_RESULT%
)
echo ========================================

exit /b %TEST_RESULT%
