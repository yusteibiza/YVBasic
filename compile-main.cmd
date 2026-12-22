@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo YVBasic - Compilar Main LLVM (Enfoque Exitoso)
echo ==========================================
echo.

REM Ejecutar vcvars64.bat primero
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

echo [OK] Entorno MSVC configurado
echo.

REM Compilar main.cpp con MSVC usando enfoque exitoso (entrecomillar rutas)
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 "/FoYVBasic.Compiler\LLVMCompiler\main.obj" "/FeYVBasic.Compiler\LLVMCompiler\compiler.exe" "YVBasic.Compiler\LLVMCompiler\main.cpp"

if %ERRORLEVEL% EQU 0 (
    echo ==========================================
    echo COMPILED EXITOSAMENTE compiler.exe creado
    echo ==========================================
) else (
    echo [ERROR] Compilacion fallo - Error code: %ERRORLEVEL%
)

endlocal
exit /b %ERRORLEVEL%
