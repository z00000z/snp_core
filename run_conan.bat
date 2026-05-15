@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

:: Default configuration
set "CONFIG=Release"

:: Parse arguments
if "%~1"=="" goto :skip_args
if /I "%~1"=="d" set "CONFIG=Debug" & goto :skip_args
if /I "%~1"=="Debug" set "CONFIG=Debug" & goto :skip_args
if /I "%~1"=="r" set "CONFIG=Release" & goto :skip_args
if /I "%~1"=="Release" set "CONFIG=Release" & goto :skip_args
:skip_args

echo ========================================
echo Building and Running snp_core with Conan
echo Configuration: %CONFIG%
echo ========================================
echo.

:: Build with tests
call build_conan.bat %CONFIG% -run
if %ERRORLEVEL% neq 0 (
    echo.
    echo Build or tests failed!
    exit /b 1
)

echo.
echo ========================================
echo All tests passed successfully!
echo ========================================

endlocal
