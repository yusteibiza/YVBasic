@echo off
setlocal enabledelayedexpansion

REM Ejecutar vcvars64.bat primero para configurar PATH/INCLUDE/LIB correctamente
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo ==========================================
echo YVBasic Runtime Tests - Compilacion con VCVars Path
echo ==========================================
echo.

REM Después de vcvars64.bat, cl.exe debe estar en PATH y VCINCLUDE en INCLUDE/LIB
where cl >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo [OK] cl.exe encontrado en PATH por vcvars64.bat
    
    REM Ahora podemos usar simplemente 'cl.exe' sin ruta completa
    set "CL=cl.exe"
) else (
    echo [WARNING] cl.exe no en PATH, usando ruta directa...
    set "CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
)

REM Cabeceras STL en VC include directory
set "VCINCLUDE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\include"

echo [OK] CL=%CL%
echo [OK] VCINCLUDE=%VCINCLUDE%

REM Verificar cabeceras STL
if exist "%VCINCLUDE%\iostream" (
    echo [OK] iostream existe en: %VCINCLUDE%
) else (
    echo [ERROR] iostream NO encontrado en VC include directory
)

echo.
echo Compilando unit_tests_runtime.exe...

REM Ejecutar cl desde PATH o con ruta directa - usar rutas bien entrecomilladas
if "%CL%" == "cl.exe" (
    echo Usando cl.exe desde PATH...
    call %CL% /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%VCINCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"
) else (
    echo Usando ruta directa...
    call "%CL%" /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%VCINCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"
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
endlocal
exit /b %ERRORLEVEL%
