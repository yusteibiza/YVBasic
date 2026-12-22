@echo off
REM Script para compilar runtime tests con cl.exe - Ruta absoluta
set "CL_EXE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
set TESTS_FILE=YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp
set RUNTIME_FILE=YVBasic.Compiler\RuntimeNative\runtime.cpp

echo ===========================================
echo   Compilando Runtime Tests - YVBasic
echo ===========================================
echo.

if exist "%CL_EXE%" (
    echo [OK] cl.exe encontrado
    echo.
    echo Compilando...
    
    "%CL_EXE%" /O2 /Fe:"unit_tests_runtime.exe" %TESTS_FILE% %RUNTIME_FILE% 2>&1
    
    if %ERRORLEVEL% EQU 0 (
        echo.
        echo COMPILED EXITOSAMENTE!
        echo.
        
        for %%A in ("unit_tests_runtime.exe") do (
            echo Archivo: %%~nxA
            echo Tamaño: %%~zA bytes
        )
        
        echo.
        echo [PRUEBAS] Ejecute con unit_tests_runtime.exe para verificar runtime
    ) else (
        echo Compilacion fallo! Verifique errores arriba.
    )
)

echo ===========================================
