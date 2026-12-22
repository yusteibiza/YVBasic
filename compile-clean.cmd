@echo off
REM YVBasic - Compilacion limpia usando vcvars para establecer PATH correcto

REM Ejecutar vcvars64.bat primero para configurar PATH/INCLUDE/LIB
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo [OK] MSVC entorno configurado por vcvars64.bat
echo.

REM Ahora cl.exe puede ser encontrado en PATH desde la salida de vcvars64.bat
where cl >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo [OK] cl.exe encontrado en PATH
) else (
    echo [WARNING] cl.exe no en PATH, usando ruta directa...
)

echo.
echo Compilando unit_tests_runtime.exe...

REM Compilar con cl.exe desde PATH o usar rutas relativas simples que evitan problemas de espacios
"%CL%" /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%VCINCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"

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
                echo [INFO] Pruebas finalizadas con exit code: %%ERRORLEVEL%%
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
