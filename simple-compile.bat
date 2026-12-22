@echo off
REM Simple compile batch - directo

set "CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe"
set "VCINCLUDE=C:\Program Files\Microsoft Visual Studio\18\Community\VC\include"

echo CL=%CL%
echo VCINCLUDE=%VCINCLUDE%

"%CL%" /nologo /O2 /GS- /EHsc /std:c++17 "/I." "%VCINCLUDE%" "/Fe:YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"

echo Exit=%ERRORLEVEL%
