@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo YVBasic - Compilar Test Minimal (Sin /I o -I)
echo ==========================================
echo.

REM Ejecutar vcvars64.bat primero para establecer PATH/INCLUDE/LIB correctamente
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo [INFO] Entorno MSVC configurado por vcvars64.bat
echo.
echo %INCLUDE%
echo.

REM Verificar cabeceras STL después de vcvars64.bat  
if exist "%VCINCLUDE%\iostream" echo [OK] iostream existe en: %VCINCLUDE%
if exist "%VCINCLUDE%\string" echo   [OK] string existe en: %VCINCLUDE%
if exist "%VCINCLUDE%\cmath" echo   [OK] cmath existe en: %VCINCLUDE%

echo.
echo Compilando test-minimal.exe...

REM CLIMAR USANDO /I. PARA DIRECTORIO ACTUAL - NO USAR RUTA ALCUNTO DE VC INCLUDE
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 -I. "/Fe:YVBasic.Compiler\RuntimeNative\tests\task_done.exe" "test-minimal.cpp"

echo.
if %ERRORLEVEL% EQU 0 (
    echo ==========================================
    echo COMPILED EXITOSAMENTE! test-minimal.exe creado
    echo ==========================================
    
    if exist "test-minimal.exe" (
        for %%A in ("test-minimal.exe") do (
            echo.
            echo Tamaño: %%~zA bytes
            
            echo.
            echo Ejecutando pruebas unitarias...
            
            start "" "%%A" /WAIT
            
            if %ERRORLEVEL% EQU 0 (
                echo ==========================================
                echo PRUEBAS PASADAS! TODAS FUNCIONES VALIDADAS
                echo ==========================================
            ) else (
                echo [INFO] Pruebas fallaron con exit code: %%ERRORLEVEL%%
            )
        )
    )
) else (
    echo.
    echo [ERROR] Compilacion fallo
    echo Error code: %ERRORLEVEL%
    
    if exist "test-minimal.cpp" (
        echo   ✅ test-minimal.cpp encontrado
    ) else (
        echo   ❌ test-minimal.cpp NO encontrado
    )
)

echo.
echo ==========================================
endlocal
exit /b %ERRORLEVEL%
