@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 "/FeYVBasic.Compiler\RuntimeNative\tests\task_done.exe" "test-bin-simple.cpp"
exit /b %ERRORLEVEL%
