@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo YVBasic - Diagnostic MSVC Environment (Correcto)
echo ==========================================
echo.

REM Ejecutar vcvars64.bat directamente en el proceso CMD actual
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo [VERIFICANDO ENTORNO MSVC DESPUES DE VCVARS64.BAT]
echo.
echo %INCLUDE%
echo %LIB%  
echo %WindowsSDKVersion%
echo.

REM Verificar cabeceras STL en VC include directory
if exist "%VCINCLUDE%\iostream" echo [OK] iostream existe en: %VCINCLUDE%
if exist "%VCINCLUDE%\string" echo   [OK] string existe en: %VCINCLUDE%
if exist "%VCINCLUDE%\cmath" echo   [OK] cmath existe en: %VCINCLUDE%

REM Verificar cabeceras C estándar (UCRT) - estas son cruciales
set "SDK_INCLUDE=C:\Program Files\Windows Kits\10\Include\"
if exist "%SDK_INCLUDE%" (
    echo [OK] Windows Kits 10 Include existe en: %SDK_INCLUDE%
    
    REM Verificar version actual de Windows SDK instalado
    for %%F in (%VCINCLUDE%\cfloat.h) do (
        if not errorlevel 1 (
            echo [OK] cfloat.h encontrado en: %%~$PATH:F
            exit /b 0
        )
    )
    
    REM Buscar en rutas alternativas para cabeceras C estándar
    for %%F in ("C:\Program Files\Windows Kits\10\Include\<any version>\cstddef.h" 
                "C:\Program Files\Windows Kits\10\Include\<any version>\float.h"
                "C:\Program Files\Windows Kits\10\Include\<any version>\ctype.h") do (
        if exist "%%~F" echo [OK] Cabecera encontrada en: %%~F
    )
    
    REM Intentar encontrar cabeceras UCRT por versión
    for %%V in (10.0 17763 18362 19041) do (
        set "VER=%%V"
        if exist "C:\Program Files\Windows Kits\10\Include\%%V\cstddef.h" (
            echo [OK] Encontrado Windows SDK versión: %%V
            exit /b 0
        )
    done
    
) else (
    echo [INFO] Buscando cabeceras UCRT en directorio SDK...
    
    REM Listar contenido de rutas comunes para SDK Include
    dir "C:\Program Files\Windows Kits" 2>nul || echo [ERROR] Windows Kits no encontrado
    
)

echo.
echo ==========================================
endlocal
exit /b %ERRORLEVEL%
