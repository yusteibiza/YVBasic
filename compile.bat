@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

set "CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
set "INCLUDE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\include"

"%CL%" /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%INCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"
