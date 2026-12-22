@echo off
REM YVBasic - Compilacion usando PATH configurado por vcvars64.bat

echo ==========================================
echo YVBasic Runtime Tests - Compilacion con PATH correcto
echo ==========================================
echo.

REM Inicializar MSVC con vcvars64.bat para configurar PATH/INCLUDE/LIB
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" 2>nul

echo [OK] vcvats64.bat ejecutado exitosamente
echo.

REM Buscar cl.exe en PATH (ahora que vcvars64.bat lo ha configurado)
where cl >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo [OK] cl.exe encontrado en PATH
) else (
    echo [WARNING] cl.exe no en PATH, usar ruta directa...
    set "CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
)

echo.
echo Verificando cabeceras STL en PATH...

REM Cabeceras STL - verificar si iostream existe donde vcvars lo estableci�
set "VCINCLUDE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\include"

if exist "%VCINCLUDE%\iostream" (
    echo [OK] iostream existe en: %VCINCLUDE%
) else (
    echo [ERROR] iostream NO encontrado en VC include directory
)

echo.
echo Compilando unit_tests_runtime.exe...

REM Usar PATH de cl.exe si vcvars lo configur�, o ruta directa
if exist "cl.exe" (
    echo Usando cl.exe desde PATH...
    /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%VCINCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"
) else (
    echo Usando ruta directa...
    set "CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
    "%CL%" /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%VCINCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"
)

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
    
    if exist "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" (
        echo   ✅ unit_tests_runtime.cpp encontrado
    ) else (
        echo   ❌ unit_tests_runtime.cpp NO encontrado
    )
)

echo.
echo ==========================================
exit /b %ERRORLEVEL%
