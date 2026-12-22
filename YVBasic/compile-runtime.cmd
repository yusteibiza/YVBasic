@echo off
set "CL_EXE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
set "VS_INCLUDE=C:\Program Files\Microsoft Visual Studio\18\VC\include"

echo ===========================================
echo   Compilando Runtime Tests - YVBasic
echo ===========================================
echo.

if exist "%CL_EXE%" (
    echo [OK] cl.exe encontrado
    
    echo.
    echo Compilando runtime.cpp...
    "%CL_EXE%" /nologo /O2 /GS- /Fe:"YVBasic.Compiler\RuntimeNative\runtime_test.exe" /EHsc /std:c++17 "/I." "/I%VS_INCLUDE%"/I"C:\Program Files (x86)\Windows Kits\10\Include\x64" "YVBasic.Compiler\RuntimeNative\runtime.cpp" 2>&1
    
    if %ERRORLEVEL% EQU 0 (
        echo.
        echo [OK] runtime_test.exe compilado
        
        echo.
        echo Compilando tests...
        "%CL_EXE%" /nologo /O2 /GS- /Fe:"YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" /EHsc /std:c++17 "/I." "/I%VS_INCLUDE%"/I"C:\Program Files (x86)\Windows Kits\10\Include\x64" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp" 2>&1
        
        if %ERRORLEVEL% EQU 0 (
            echo.
            echo ===========================================
            echo COMPILED EXITOSAMENTE!
            echo ===========================================
            
            if exist "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" (
                for %%A in ("YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe") do (
                    echo Tamaño: %%~zA bytes
                )
                
                echo.
                echo ===========================================
                echo EJECUTANDO PRUEBAS UNITARIAS
                echo ===========================================
                
                start "YVBasic Runtime Tests" "%%A" /WAIT
            ) else (
                echo ERROR: Ejecutable no creado
            )
        ) else (
            echo.
            echo [ERROR] Tests fallaron en compilacion
            echo.
            type nul
        )
    ) else (
        echo.
        echo [ERROR] runtime.cpp no compilado correctamente
    )
) else (
    echo [ERROR] cl.exe no encontrado
)

echo ===========================================
pause
