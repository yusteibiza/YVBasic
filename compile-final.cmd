@echo off
set CL=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe

echo ===========================================
echo   YVBasic - Compilando Tests Runtime
echo ===========================================
echo.

"%CL%" /nologo /O2 /GS- /Fe:"YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" /EHsc /std:c++17 "/I." "/IC:\Program Files\Microsoft Visual Studio\18\VC\include"/I"C:\Program Files (x86)\Windows Kits\10\Include\x64" "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.cpp" "YVBasic.Compiler\RuntimeNative\runtime.cpp"

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ===========================================
    echo COMPILED!
    echo ===========================================
    
    if exist "YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe" (
        for %%A in ("YVBasic.Compiler\RuntimeNative\tests\unit_tests_runtime.exe") do (
            echo.
            echo Size: %%~zA bytes
            echo.
            echo [RUN] Starting tests...
            %%A
            echo.
            echo ===========================================
        )
    )
)
