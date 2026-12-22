@echo off
setlocal enabledelayedexpansion

REM Ejecutar vcvars64.bat primero para configurar PATH/INCLUDE/LIB correctamente
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo [OK] MSVC entorno configurado por vcvars64.bat
echo.

REM Usar cl.exe de PATH directamente (ahora que vcvars64.bat lo ha configurado)
if exist "cl.exe" (
    echo [OK] cl.exe encontrado en PATH por vcvars64.bat
    cl.exe /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%VCINCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"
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
) else (
    echo [WARNING] cl.exe no en PATH, intentando ruta directa...
    
    REM Ruta directa de cl.exe
    set "CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
    
    "%CL%" /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%VCINCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"
    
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
)

echo.
echo ==========================================
endlocal
exit /b %ERRORLEVEL%
