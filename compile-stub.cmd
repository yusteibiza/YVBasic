@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

REM Compilar stub nativo funcional PE32 para YVBasic IDE
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 "/FoYVBasic.IDE\IDE.exe" "/FeYVBasic.IDE\IDE.exe" "stubs\native-stub.cpp"

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ==========================================
    echo COMPILED EXITOSAMENTE YVBasic IDE PE32 Nativo
    echo ==========================================
    echo Tamaño: %%~zA bytes
) else (
    echo [ERROR] Compilacion fallo - Error code: %ERRORLEVEL%
)

exit /b %ERRORLEVEL%
