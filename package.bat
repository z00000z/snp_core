@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

:: 默认配置
set "CONFIG=Release"
set "VERSION=1.0.0"
set "PACKAGE_NAME=snp_core"

:: 解析参数
if "%~1"=="" goto :skip_args
if /I "%~1"=="d" set "CONFIG=Debug" & goto :skip_args
if /I "%~1"=="Debug" set "CONFIG=Debug" & goto :skip_args
if /I "%~1"=="r" set "CONFIG=Release" & goto :skip_args
if /I "%~1"=="Release" set "CONFIG=Release" & goto :skip_args
:skip_args

set "BUILD_DIR=build\x64-%CONFIG%"
set "PACKAGE_DIR=%PACKAGE_NAME%-%VERSION%-%CONFIG%"

echo ========================================
echo Packaging snp_core
echo Configuration: %CONFIG%
echo Version: %VERSION%
echo ========================================
echo.

:: 检查构建目录是否存在
if not exist "%BUILD_DIR%" (
    echo Error: Build directory not found: %BUILD_DIR%
    echo Please build the project first using: build.bat %CONFIG%
    exit /b 1
)

:: 清理旧的打包目录
if exist "%PACKAGE_DIR%" (
    echo Cleaning old package directory...
    rmdir /S /Q "%PACKAGE_DIR%"
)

:: 创建打包目录结构
echo Creating package directory structure...
mkdir "%PACKAGE_DIR%\bin"
mkdir "%PACKAGE_DIR%\lib"
mkdir "%PACKAGE_DIR%\include\snp_core"
mkdir "%PACKAGE_DIR%\docs"

:: 复制 DLL
echo Copying DLL...
if exist "%BUILD_DIR%\bin\snp_core.dll" (
    copy /Y "%BUILD_DIR%\bin\snp_core.dll" "%PACKAGE_DIR%\bin\" >nul
    echo   [OK] snp_core.dll
) else (
    echo   [ERROR] snp_core.dll not found!
    exit /b 1
)

:: 复制导入库
echo Copying import library...
if exist "%BUILD_DIR%\lib64\snp_core.lib" (
    copy /Y "%BUILD_DIR%\lib64\snp_core.lib" "%PACKAGE_DIR%\lib\" >nul
    echo   [OK] snp_core.lib
) else (
    echo   [ERROR] snp_core.lib not found!
    exit /b 1
)

:: 复制头文件
echo Copying headers...
if exist "include\snp_core\*.h" (
    copy /Y "include\snp_core\*.h" "%PACKAGE_DIR%\include\snp_core\" >nul
    echo   [OK] Headers copied
) else (
    echo   [ERROR] Headers not found!
    exit /b 1
)

:: 复制 README
echo Copying documentation...
if exist "README.md" (
    copy /Y "README.md" "%PACKAGE_DIR%\docs\" >nul
    echo   [OK] README.md
)

:: 创建使用示例
echo Creating usage example...
(
echo # snp_core Usage Example
@echo.
echo ## C++ API
@echo.
echo ```cpp
@echo #include "snp_core/SnpCore.h"
@echo #include ^<iostream^>
@echo.
echo int main^(^) {
echo     snp_core::SnpCore core;
echo     core.initialize^(^);
echo     
echo     int result = core.add^(10, 20^);
echo     std::cout ^<^< "10 + 20 = " ^<^< result ^<^< std::endl;
echo     
echo     core.shutdown^(^);
echo     return 0;
echo }
echo ```
@echo.
echo ## C API
@echo.
echo ```c
@echo #include "snp_core/SnpCore.h"
echo #include ^<stdio.h^>
@echo.
echo int main^(^) {
echo     void* handle = snp_core_create^(^);
echo     int result = snp_core_add^(handle, 10, 20^);
echo     printf^("10 + 20 = %%d\n", result^);
echo     snp_core_destroy^(handle^);
echo     return 0;
echo }
echo ```
@echo.
echo ## Visual Studio Project Settings
@echo.
echo 1. C/C++ ^-^> General ^-^> Additional Include Directories:
@echo    `%%PACKAGE_DIR%%\include`
@echo.
echo 2. Linker ^-^> General ^-^> Additional Library Directories:
@echo    `%%PACKAGE_DIR%%\lib`
@echo.
echo 3. Linker ^-^> Input ^-^> Additional Dependencies:
@echo    `snp_core.lib`
@echo.
echo 4. Post-Build Event ^-^> Command Line:
@echo    `xcopy /Y "%%PACKAGE_DIR%%\bin\snp_core.dll" "$(OutDir)"`
) > "%PACKAGE_DIR%\docs\USAGE.md"
echo   [OK] USAGE.md

:: 创建 CMake 配置示例
echo Creating CMake config example...
(
echo # Example CMakeLists.txt for using snp_core
@echo.
echo cmake_minimum_required^(VERSION 3.10^)
echo project^(MyProject^)
@echo.
echo # Set snp_core path
echo set^(SNP_CORE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/snp_core"^)
@echo.
echo # Add include directories
echo include_directories^(${SNP_CORE_ROOT}/include^)
@echo.
echo # Add library directories
echo link_directories^(${SNP_CORE_ROOT}/lib^)
@echo.
echo add_executable^(myapp main.cpp^)
@echo.
echo # Link snp_core
echo target_link_libraries^(myapp snp_core.lib^)
@echo.
echo # Copy DLL to output directory
echo add_custom_command^(TARGET myapp POST_BUILD
@echo     COMMAND ${CMAKE_COMMAND} -E copy_if_different
@echo     "${SNP_CORE_ROOT}/bin/snp_core.dll"
@echo     ^<TARGET_FILE_DIR:myapp^>
@echo ^)
) > "%PACKAGE_DIR%\docs\CMakeLists.example.txt"
echo   [OK] CMakeLists.example.txt

:: 创建打包信息文件
echo Creating package info...
(
echo Package: snp_core
echo Version: %VERSION%
echo Configuration: %CONFIG%
echo Build Date: %date% %time%
echo.
echo Contents:
echo   - bin/snp_core.dll       : Runtime library (required for execution)
echo   - lib/snp_core.lib       : Import library (required for linking)
echo   - include/snp_core/*.h   : Header files (required for compilation)
echo   - docs/                  : Documentation and examples
echo.
echo Usage:
echo   1. Copy bin/snp_core.dll to your application directory or system PATH
echo   2. Add include/ to your compiler's include path
echo   3. Add lib/ to your linker's library path
echo   4. Link against snp_core.lib
) > "%PACKAGE_DIR%\PACKAGE_INFO.txt"
echo   [OK] PACKAGE_INFO.txt

:: 创建压缩包
echo.
echo Creating archive...
if exist "%PACKAGE_NAME%-%VERSION%-%CONFIG%.zip" (
    del /F /Q "%PACKAGE_NAME%-%VERSION%-%CONFIG%.zip"
)

:: 使用 PowerShell 创建 zip 文件
powershell -Command "Compress-Archive -Path '%PACKAGE_DIR%' -DestinationPath '%PACKAGE_NAME%-%VERSION%-%CONFIG%.zip' -Force"

if %ERRORLEVEL%==0 (
    echo   [OK] %PACKAGE_NAME%-%VERSION%-%CONFIG%.zip created
) else (
    echo   [WARNING] Failed to create zip archive
    echo   Package is available in directory: %PACKAGE_DIR%
)

echo.
echo ========================================
echo Package created successfully!
echo.
echo Directory: %PACKAGE_DIR%
echo Archive:   %PACKAGE_NAME%-%VERSION%-%CONFIG%.zip
echo ========================================

endlocal
