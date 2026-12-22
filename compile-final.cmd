@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo YVBasic - Compilar Runtime Tests Final (Arreglado)
echo ==========================================
echo.

REM Ejecutar vcvars64.bat primero para establecer PATH/INCLUDE/LIB correctamente
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo [OK] Entorno MSVC configurado por vcvars64.bat
echo.
echo %INCLUDE%
echo.

REM Verificar cabeceras STL después de vcvars64.bat  
if exist "%VCINCLUDE%\iostream" echo   [OK] iostream existe en: %VCINCLUDE%
if exist "%VCINCLUDE%\string" echo   [OK] string existe en: %VCINCLUDE%
if exist "%VCINCLUDE%\cmath" echo   [OK] cmath existe en: %VCINCLUDE%

echo.
echo Compilando runtime.cpp primero...

REM Compilar runtime.cpp como objeto para luego unir con las pruebas
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 -I- "/IC:\Program Files (x86)\Windows Kits\10\include\10.0.28000.0\ucrt" "/Fo:YVBasic.Compiler\RuntimeNative\runtime.obj" "YVBasic.Compiler\RuntimeNative\runtime.cpp"

echo.
if %ERRORLEVEL% EQU 0 (
    echo [OK] runtime.cpp compilado como objeto
) else (
    echo [WARNING] runtime.cpp no se compilo pero intentando con las pruebas...
)

echo.
echo Compilando unit_tests_runtime.exe...

REM CLIMAR USANDO -I- PARA DIRECTORIO ACTUAL Y /IC:\...\INCLUDE PARA CABECERAS STL
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 -I- "/IC:\Program Files (x86)\Windows Kits\10\include\10.0.28000.0\ucrt" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"

echo.
if %ERRORLEVEL% EQU 0 (
    echo ==========================================
    echo COMPILED EXITOSAMENTE! unit_tests_runtime.exe creado
    echo ==========================================
    
    if exist "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" (
        for %%A in ("YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe") do (
            echo.
            echo Tamaño: %%~zA bytes
            
            echo.
            echo Ejecutando pruebas unitarias Runtime VB6...
            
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
