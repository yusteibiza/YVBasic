@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

REM Compilar runtime.cpp como objeto primero (necesario cuando hay múltiples fuentes)
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 "/FoYVBasic.Compiler\RuntimeNative\runtime.obj" "YVBasic.Compiler\RuntimeNative\runtime.cpp"

REM Luego compilar test
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 "/FeYVBasic.Compiler\RuntimeNative\tests\task_done.exe" "test-bin-func.cpp"
exit /b %ERRORLEVEL%
