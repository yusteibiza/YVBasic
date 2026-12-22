@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

REM Compilar pruebas Runtime unitarias - timeout 180s AGENTS.md
cl.exe /nologo /O2 /GS- /EHsc /std:c++17 ^
    "/FoYVBasic.Compiler\RuntimeNative\bin\unit_tests_runtime.exe" ^
    "/FeYVBasic.Compiler\RuntimeNative\bin\unit_tests_runtime.exe" ^
    "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp"

exit /b %ERRORLEVEL%
