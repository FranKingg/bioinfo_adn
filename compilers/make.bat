@echo off
REM Script de compilación para Windows

set DIR_DESTINO=..\
set SRC_DIR=..\src

set TARGET_NAME=bio.exe
set TARGET=%DIR_DESTINO%%TARGET_NAME%
set COMPILER=gcc
set CFLAGS=-Wall -Wextra -std=c99 -g
set SOURCE_FILES=%SRC_DIR%\main.c %SRC_DIR%\trie.c

REM La clave: indicarle a GCC dónde buscar el archivo trie.h
set INCLUDE_FLAG=-I%SRC_DIR%

:COMPILE
echo.
echo Compilando BioSearch...
echo.

%COMPILER% %CFLAGS% %SOURCE_FILES% %INCLUDE_FLAG% -o %TARGET%

if %errorlevel% equ 0 (
    echo.
    echo Exito! El ejecutable se ha creado como: %TARGET%
    echo.
) else (
    echo.
    echo ERROR: La compilacion ha fallado. Revisa los mensajes de GCC.
    echo.
)
goto :EOF

:CLEAN
echo.
echo Limpiando archivos binarios de la carpeta principal...
del /f /q %TARGET%
del /f /q %DIR_DESTINO%bio
echo.
echo Limpieza completa.
goto :EOF

REM --- Lógica de Comando (igual que antes) ---
if "%1"=="" goto COMPILE
if /i "%1"=="COMPILE" goto COMPILE
if /i "%1"=="CLEAN" goto CLEAN
if /i "%1"=="HELP" goto HELP
echo Error: Comando desconocido. Use MAKE HELP.
goto :EOF