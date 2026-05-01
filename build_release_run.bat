@echo off
setlocal enabledelayedexpansion

REM ============================================================
REM PhysicsTeacherCpp build script
REM ============================================================
REM Change QT_PREFIX if your Qt version is installed somewhere else.
REM Use a Qt MinGW kit with the matching MinGW compiler.
REM Example paths:
REM   C:\Qt\6.11.0\mingw_64
REM   C:\Qt\6.8.0\mingw_64
REM ============================================================

set QT_PREFIX=C:\Qt\6.11.0\mingw_64
set MINGW_BIN=C:\Qt\Tools\mingw1310_64\bin

set PATH=%MINGW_BIN%;%QT_PREFIX%\bin;%PATH%

if exist build (
    echo Removing old build folder...
    rmdir /s /q build
)

echo Configuring PhysicsTeacherCpp...
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=%QT_PREFIX% -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto fail

echo Building PhysicsTeacherCpp...
cmake --build build
if errorlevel 1 goto fail

echo.
echo Running PhysicsTeacherCpp...
build\PhysicsTeacherCpp.exe
exit /b 0

:fail
echo.
echo Build failed. Check the Qt path, MinGW path, and compiler kit match.
exit /b 1
