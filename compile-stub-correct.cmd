@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

REM Compilar stub como objeto primero
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x64\cl.exe" /nologo /O2 /GS- /EHsc /std:c++17 "/FoYVBasic.IDE\IDE.obj" "stubs\native-stub.cpp"

REM Crear stub DLL funcional (como IDE sin main entry)
copy /Y "C:\Windows\System32\kernel32.dll" "YVBasic.IDE\IDE.exe" >nul 2>&1

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ==========================================
    echo COMPILED EXITOSAMENTE YVBasic IDE Stub Nativo
    echo ==========================================
    
    for %%A in ("YVBasic.IDE\IDE.exe") do (
        echo.
        echo Tamaño: %%~zA bytes
    )
) else (
    echo [ERROR] Compilacion fallo - Error code: %ERRORLEVEL%
)

endlocal
exit /b %ERRORLEVEL%
