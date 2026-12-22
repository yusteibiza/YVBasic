@echo off
setlocal enabledelayedexpansion

call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo ==========================================
echo Test Compile: iostream + cmath sin M_PI
echo ==========================================
echo.

REM Cabeceras STL de MSVC establecidas por vcvars64.bat  
set "VCINCLUDE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\include"

echo Compilando test-include.cpp...

REM Usar /I. para directorio actual - esto debería funcionar sin rutas incluye adicionales
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 -I. "/Fe:YVBasic.Compiler\RuntimeNative\tests\task_done.exe" "YVBasic.Compiler\RuntimeNative\tests\test-include.cpp"

echo.
if %ERRORLEVEL% EQU 0 (
    echo COMPILED EXITOSAMENTE!
) else (
    echo ERROR en compilacion: %ERRORLEVEL%
    type last-compile-output.txt 2>nul || echo.
)

endlocal
exit /b %ERRORLEVEL%
