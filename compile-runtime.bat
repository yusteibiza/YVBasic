@echo off
REM Script para compilar runtime tests con cl.exe
set "CL_EXE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
set TESTS_FILE=YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp
set RUNTIME_FILE=YVBasic.Compiler\RuntimeNative\runtime.cpp
set OUTPUT_FILE=YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe

echo ===========================================
echo   Compilando Runtime Tests - YVBasic
echo ===========================================
echo.

if exist "%CL_EXE%" (
    echo [OK] cl.exe encontrado: %CL_EXE%
    echo.
    echo [INFO] Compilacion...
    
    "%CL_EXE%" /O2 /Fe:"%OUTPUT_FILE%" %TESTS_FILE% %RUNTIME_FILE% 2>&1
    
    if %ERRORLEVEL% EQU 0 (
        echo.
        echo ===========================================
        echo COMPILED EXITOSAMENTE!
        echo ===========================================
        echo.
        
        if exist "%OUTPUT_FILE%" (
            for %%A in ("%OUTPUT_FILE%") do (
                echo Archivo: %%~nxA
                echo Tamaño: %%~zA bytes
            )
        )
        
        echo.
        echo [SIGUIENTE] Ejecute con: %OUTPUT_FILE%
    ) else (
        echo.
        echo Compilacion fallo! Verifique errores arriba.
    )
) else (
    echo Error: cl.exe no encontrado
)

echo ===========================================
pause
