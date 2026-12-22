@echo off
setlocal enabledelayedexpansion

echo ===========================================
echo   YVBasic Runtime Tests - Compilando y Ejecutando
echo ===========================================
echo.

REM Verificar SDK de Windows
if exist "C:\Program Files (x86)\Windows Kits\10\Include\x64" (
    set WININCLUDE=C:\Program Files (x86)\Windows Kits\10\Include
) else if exist "C:\Windows Kits\10\Include\x64" (
    set WININCLUDE=C:\Windows Kits\10\Include
) else (
    set WININCLUDE=
    echo [ADVERTENCIA] Windows Kits\10\Include no encontrado, usaremos rutas basicas
)

REM Compilador cl.exe
set CL="C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"

echo [INFO] Cl.exe: %CL%
if exist "%CL%" (
    echo [OK] cl.exe disponible
    
    REM Rutas de_include_ 
    set INCLUDE_ARGS=/I"." /I"C:\Program Files\Microsoft Visual Studio\18\VC\include"
    if not defined WININCLUDE (
        echo [ADVERTENCIA] Sin Windows Kits, compilando sin include extra
    ) else (
        set INCLUDE_ARGS=!INCLUDE_ARGS!/I!WININCLUDE!
    )

    echo.
    echo Compilando runtime.cpp...
    
    "%CL%" /nologo /O2 /GS- /EHsc /std:c++17 !INCLUDE_ARGS!/Fe:"YVBasic.Compiler\RuntimeNative\runtime_test.exe" "YVBasic.Compiler\RuntimeNative\runtime.cpp" >nul 2>&1
    
    if %ERRORLEVEL% EQU 0 (
        echo [OK] runtime_test.exe compilado
        
        echo.
        echo Compilando tests unitarios...
        
        "%CL%" /nologo /O2 /GS- /EHsc /std:c++17 !INCLUDE_ARGS!/Fe:"YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp" >nul 2>&1
        
        if %ERRORLEVEL% EQU 0 (
            echo.
            echo ===========================================
            echo COMPILED EXITOSAMENTE!
            echo ===========================================
            
            if exist "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" (
                for %%A in ("YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe") do (
                    echo.
                    echo Archivo: unit_tests_runtime.exe
                    echo Tamanho: %%~zA bytes
                    echo.
                    
                    echo ===========================================
                    echo EJECUTANDO PRUEBAS UNITARIAS
                    echo ===========================================
                    
                    start "YVBasic Runtime Tests" %%A /WAIT
                    
                )
            ) else (
                echo ERROR: Ejecutable unit_tests_runtime.exe no creado despues de compilacion exitosa
            )
        ) else (
            echo.
            echo [ERROR] Compilacion de tests fallo!
            echo Verifique los mensajes arriba
            echo.
            type nul >"%TEMP%\compile_error.log" 2>nul || true
        )
    ) else (
        echo.
        echo [ERROR] runtime.cpp no compilado!
        echo Verifique los mensajes de error arriba
        echo.
    )
) else (
    echo [ERROR] cl.exe no encontrado en %CL%
)

echo ===========================================
pause
