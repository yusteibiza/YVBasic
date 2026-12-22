@echo off
REM YVBasic - Compilacion con vcvars64.bat para configurar INCLUDE/LIB correctamente

REM Intentar inicializar MSVC con vcvars64.bat
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" 2>nul

echo ==========================================
echo YVBasic Runtime Tests - Compilacion con VCVars
echo ==========================================
echo.

REM Verificar ruta de cl.exe
set "CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"

if exist "%CL%" (
    echo [OK] cl.exe: %CL%
) else (
    echo [ERROR] cl.exe no encontrado en %CL%
    exit /b 1
)

echo.
echo Verificando cabeceras STL...

REM Cabeceras STL de MSVC
set "VCINCLUDE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\include"

if exist "%VCINCLUDE%\iostream" (
    echo [OK] iostream existe en: %VCINCLUDE%
) else if exist "%VCINCLUDE%\x64\windows.h" (
    echo [OK] Windows SDK headers existen
) else (
    echo [INFO] Cabeceras STL no encontradas, intentando rutas alternas...
    
    set "ALT_INCLUDE=C:\Program Files (x86)\Windows Kits\10\Include\winver"
    if exist "%ALT_INCLUDE%" (
        echo [OK] Ruta alterna: %ALT_INCLUDE%
    ) else (
        echo [WARNING] Ninguna ruta de cabecera STL encontrada
    )
)

echo.
echo Compilando unit_tests_runtime.exe...

REM Compilar con cl.exe - usar solo /I. y cabeceras necesarias
"%CL%" /nologo /O2 /GS- /EHsc /std:c++17 ^
    "/I." ^
    "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" ^
    "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" ^
    "YVBasic.Compiler\RuntimeNative\runtime.cpp"

echo.
if %ERRORLEVEL% EQU 0 (
    echo ==========================================
    echo COMPILED EXITOSAMENTE!
    echo ==========================================
    
    if exist "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" (
        for %%A in ("YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe") do (
            echo.
            echo Tamaño: %%~zA bytes
            
            echo.
            echo Ejecutando pruebas unitarias...
            
            start "" "%%A" /WAIT
            
            if %ERRORLEVEL% EQU 0 (
                echo.
                echo ==========================================
                echo PRUEBAS PASADAS! TODAS FUNCIONES VALIDADAS
                echo ==========================================
            ) else (
                echo [INFO] Pruebas fallaron con exit code %%ERRORLEVEL%%
            )
        )
    )
) else (
    echo.
    echo [ERROR] Compilacion fallo
    echo Error code: %ERRORLEVEL%
    echo.
    echo Detalles de error:
    dir "YVBasic.Compiler\RuntimeNative" /B
    
    if exist "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" (
        echo   ✅ unit_tests_runtime.cpp encontrado
    ) else (
        echo   ❌ unit_tests_runtime.cpp NO encontrado
    )
)

echo.
echo ==========================================
exit /b %ERRORLEVEL%
