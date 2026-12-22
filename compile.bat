@echo off
cl.exe /nologo /O2 /GS- /Fe:"YVBasic.Compiler\RuntimeNative\runtime_test.exe" /EHsc /std:c++17 "YVBasic.Compiler\RuntimeNative\runtime.cpp" && echo SUCCESS || echo FAILED
