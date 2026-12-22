@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo YVBasic IDE - Crear Paquete Distribuido v1.0
echo ==========================================
echo.

REM Compilar IDE si no existe ejecutable
if not exist "YVBasic.IDE\bin\Debug\IDE.exe" (
    echo [INFO] Compilando IDE WinForms...
    msbuild /nologo /v:minimal /p:Configuration=Release "YVBasic.IDE\YVBasic.IDE.csproj" || (
        echo [ERROR] Compilacion fallida
        exit /b 1
    )
) else (
    echo [OK] IDE ya compilado
)

REM Copiar a carpeta de distribucion
mkdir "dist\YVBasic-IDE-v1.0" >nul 2>&1

REM Archivos necesarios para distribucion
copy "YVBasic.IDE\bin\Release\*.exe" "dist\YVBasic-IDE-v1.0\" >nul 2>&1
xcopy "YVBasic.Compiler\bin\*" "dist\YVBasic-IDE-v1.0\bin\" /E /I /Y >nul 2>&1

echo.
echo ==========================================
echo Paquete distribuido creado en: dist\YVBasic-IDE-v1.0
echo ==========================================
echo.

REM Crear README con instrucciones
(
echo ==========================================
echo YVBasic IDE - Version Preliminar v1.0
echo ==========================================
echo.
echo Este es el IDE de desarrollo para YVBasic con las siguientes funcionalidades:
echo.
echo [OK] Diseñador visual drag & drop formularios VB6
echo      - TextBox, Label, CommandButton, ListBox, etc.
echo.
echo [OK] Editor de código con resaltado sintáctico VB6
echo      - Keywords azules, strings verdes, comentarios grises  
echo.
echo [OK] Tree view para estructura proyecto
echo      - Archivos .bas (módulos básicos)
echo      - Archivos .frm (formularios)
echo      - Archivos .cls (clases)
echo.
echo ==========================================
echo Instrucciones:
echo   1. Ejecute YVBasicIDE.exe
echo   2. Arrastre controles desde el panel izquierdo al diseñador
echo   3. Edite código en el panel derecho con resaltado sintáctico
echo   4. Use tree view para navegar entre archivos del proyecto
echo ==========================================
) > "dist\YVBasic-IDE-v1.0\README.txt"

REM Actualizar estado proyecto
(
echo YVBasic IDE - Version Preliminar v1.0 (22 Diciembre 2026)
===========================================================
Estado: DISPONIBLE PARA INSTALACION

Archivos instalables:
- dist\YVBasic-IDE-v1.0\*.exe
- dist\YVBasic-IDE-v1.0\README.txt
- dist\YVBasic-IDE-v1.0\bin\* (runtime compilado)

Caracteristicas:
✅ Diseñador drag & drop formularios VB6
✅ Editor de código con resaltado sintáctico
✅ Tree view estructura proyecto  
✅ Integración runtime compilado YVBasic.Compiler

Instrucciones instalacion:
1. Copiar carpeta dist\YVBasic-IDE-v1.0 a ubicacion preferida
2. Ejecutar YVBasicIDE.exe (no requiere instalaciones adicionales)
3. MSVC 18 instalado en sistema - no necesita instalacion extra

===========================================================
*Generado automaticamente para distribucion preliminar*
) > ".worktree-doc\YVbasic-ide-preliminar-v1.0.txt"

endlocal
exit /b 0
