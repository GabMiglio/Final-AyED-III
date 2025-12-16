@echo off
echo ========================================
echo Compilando Sistema de Atencion...
echo ========================================

REM Compilar todos los archivos fuente
g++ -c src/Cliente.cpp -o src/Cliente.o
g++ -c src/Vehiculo.cpp -o src/Vehiculo.o
g++ -c src/Service.cpp -o src/Service.o
g++ -c src/FichaAtencion.cpp -o src/FichaAtencion.o
g++ -c src/SistemaAtencion.cpp -o src/SistemaAtencion.o
g++ -c main.cpp -o main.o

REM Enlazar todos los archivos objeto
g++ main.o src/Cliente.o src/Vehiculo.o src/Service.o src/FichaAtencion.o src/SistemaAtencion.o -o programa.exe

REM Verificar si la compilación fue exitosa
if exist programa.exe (
    echo.
    echo ========================================
    echo Compilacion exitosa!
    echo Ejecutable: programa.exe
    echo ========================================
    
    REM Limpiar archivos objeto
    echo Limpiando archivos temporales...
    del /Q *.o src\*.o 2>nul
    
    echo.
    echo Ejecutando el programa...
    echo.
    programa.exe
) else (
    echo.
    echo ========================================
    echo Error en la compilacion
    echo ========================================
)

pause
