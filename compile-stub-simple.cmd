@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

REM Crear stub DLL funcional sin main entry point (solo DllMain exportado)
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 \
"/FoYVBasic.IDE\IDE.dll.obj" \
"/FeYVBasic.IDE\IDE.dll" \
stubs\native-stub-simple.cpp

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ==========================================
    echo COMPILED EXITOSAMENTE YVBasic IDE Stub DLL Funcional
    echo ==========================================
    
    for %%A in ("YVBasic.IDE\IDE.dll") do (
        echo.
        echo Tamaño: %%~zA bytes
        
        REM También crear stub .exe placeholder
        copy /Y "%%A" "YVBasic.IDE\IDE.exe" >nul 2>&1
    )
) else (
    echo [ERROR] Compilacion fallo - Error code: %ERRORLEVEL%
    exit /b 1
)

exit /b 0
