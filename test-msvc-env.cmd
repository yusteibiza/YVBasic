@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo YVBasic - Diagnostic MSVC Environment
echo ==========================================
echo.

REM Ejecutar vcvars64.bat directamente en el proceso CMD actual (no spawnar nuevo shell)
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo [VERIFICANDO ENTORNO MSVC]
echo.
echo %INCLUDE%
echo %LIB%
echo %WindowsSDKVersion%
echo %VCToolsVersion%
echo.

REM Verificar que cl.exe es accesible y mostrar su ruta
where cl >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo [OK] cl.exe encontrado en PATH
) else (
    echo [WARNING] cl.exe no en PATH, usando ruta directa...
    set "CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
)

REM Verificar físicamente cabeceras UCRT en SDK Windows 10/11
set "UCRT=C:\Program Files (x86)\Windows Kits\10\Include\winver"
if exist "%UCRT%" (
    echo [OK] Windows Kits 10 existe
    echo   Version: %WindowsSDKVersion%
) else (
    echo [INFO] Buscar Windows Kits 10...
    
    REM Intentar ruta alternativa con versiones comunes
    for %%V in (10.0.19041.0 10.0.17763.0 10.0.18362.0) do (
        set "KITS=C:\Program Files (x86)\Windows Kits\10\Include\%%V"
        if exist "%KITS%" (
            echo [OK] Encontrado Windows Kits 10: %%~V
            exit /b 0
        )
    )
    
    set "KITS=C:\Program Files (x86)\Windows Kits\10\Include"
    if not exist "%KITS%" (
        echo [ERROR] Windows Kits 10 no encontrado - verificar instalacion SDK
    )
)

echo.
echo Verificando cabeceras individuales...
if exist "%VCINCLUDE%\iostream" echo   [OK] iostream existe
if exist "%VCINCLUDE%\string" echo   [OK] string existe
if exist "%VCINCLUDE%\cmath" echo   [OK] cmath existe
if exist "%VCINCLUDE%\float.h" echo   [OK] float.h existe
if exist "%VCINCLUDE%\ctype.h" echo   [OK] ctype.h existe

echo.
echo ==========================================
endlocal
exit /b 0
