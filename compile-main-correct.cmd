@echo off
setlocal enabledelayedexpansion

echo YVBasic - Compilar Main LLVM

call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 -I- "/IC:\Program Files (x86)\Windows Kits\10\include\10.0.28000.0\ucrt" "/FoYVBasic.Compiler\LLVMCompiler\main.obj" "/FeYVBasic.Compiler\LLVMCompiler\compiler.exe" "YVBasic.Compiler\LLVMCompiler\main.cpp"

exit /b %ERRORLEVEL%
