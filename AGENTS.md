## Reglas obligatorias de ejecución y pruebas

- Nunca ejecutar pruebas sin un timeout.
- Timeout máximo de ejecución de programas de prueba: 30 segundos.
- Timeout máximo de compilación: 180 segundos.
- Si un proceso supera el timeout, detenerlo e investigar.
- Nunca repetir una prueba bloqueada sin corregir su causa.
- Nunca dejar procesos bloqueados en segundo plano.
- No considerar una prueba correcta hasta que el proceso finalice.
- No avanzar a otra fase si existen errores críticos pendientes.
- Comprobar que todos los bucles del Parser consumen tokens.
- Añadir pruebas de regresión para cada bloqueo corregido.
- Está terminantemente prohibido declarar una funcionalidad como implementada,
compilada o funcional sin evidencias verificables obtenidas mediante pruebas reales.
Si no se puede comprobar, debe marcarse explícitamente como no verificada.

## Compilación y pruebas verificadas en Windows

Ejecutar desde la raíz con PowerShell 7.4 o posterior. Usar los scripts existentes; también admiten invocación por ruta absoluta desde otro directorio. Entrecomillar las rutas que contengan espacios.

```powershell
dotnet --list-sdks
pwsh -NoProfile -NonInteractive -File ./scripts/clean.ps1
pwsh -NoProfile -NonInteractive -File ./scripts/build.ps1 -Configuration Release
pwsh -NoProfile -NonInteractive -File ./scripts/publish.ps1 -Configuration Release
pwsh -NoProfile -NonInteractive -File ./scripts/test.ps1 -Configuration Release -SmokeIde
```

| Script validado | Qué hace |
|---|---|
| `scripts/clean.ps1` | Limpia `bin/`, `obj/` y otras salidas conocidas. `-IncludeDistribution` elimina también la publicación del IDE; `-WhatIf` muestra qué se eliminaría. |
| `scripts/build.ps1` | Localiza Visual Studio mediante `vswhere` y usa su MSBuild x64 para restaurar y compilar `YVBasic.sln`, primero con `Platform=x64` y luego con `Platform=x86`. La segunda configuración selecciona `Win32` en los proyectos C++; el IDE sigue siendo x64. No usar `dotnet build YVBasic.sln` para la solución mixta con `.vcxproj`. |
| `scripts/publish.ps1` | Publica el IDE real con `dotnet publish`, `win-x64` y `--self-contained false`, en `dist/IDE/Release/`. Se requiere .NET Desktop Runtime 11 x64 para ejecutarlo. |
| `scripts/test.ps1` | Ejecuta xUnit sobre los proyectos ya compilados y las pruebas C++ de Win32 y x64, comprobando sus cabeceras PE y la ausencia de cabecera CLR. `-SmokeIde` abre el IDE publicado, comprueba los cuatro controles mediante UI Automation y cierra el proceso. Requiere una sesión de escritorio activa, sin intervención humana. |

Para ejecutar las pruebas sin escritorio, tras compilar:

```powershell
pwsh -NoProfile -NonInteractive -File ./scripts/test.ps1 -Configuration Release
```

Versiones verificadas en el entorno de recuperación:

- SDK .NET **11.0.101**, seleccionado por `global.json`; .NET Desktop Runtime x64 **11.0.1**.
- Visual Studio **2026** (18), MSBuild **18.13.2**, toolset MSVC **v145**, herramientas VC **14.52.37025** y `cl.exe` **19.52.37032.0**.
- Windows SDK y cabeceras UCRT **10.0.28000.0**, seleccionados por MSBuild en Win32 y x64. Los proyectos solicitan `WindowsTargetPlatformVersion=10.0`.
- LLVM/Clang **23.1.7**, usado con `llvm-readobj` para verificar COFF x86/x64 e inspeccionar importaciones. LLD **23.1.7** está instalado; el compilador de YVBasic aún no lo invoca ni emite PE desde VB6.

## Integridad de las pruebas

- Está prohibido cambiar resultados esperados, rebajar aserciones o aumentar tolerancias para que pase una prueba que detecta un defecto. No retirar casos, añadir omisiones ni filtrar pruebas fallidas para presentar una suite como correcta.
- No sustituir la ejecución real por valores fijos, stubs o binarios prefabricados. No silenciar excepciones, ignorar códigos de salida ni contar pruebas omitidas o con timeout como aprobadas.
- Si falla una prueba, reproducir el fallo con timeout e investigar la causa. Corregir la implementación si contradice el requisito. Cambiar una prueba solo para corregir un error demostrable en ella, reflejar un requisito autorizado o añadir cobertura; documentar el motivo y conservar la comprobación de la regresión.

## Ejecución no interactiva

- Está prohibido usar comandos que esperen entrada o confirmación: `PAUSE`, `SET /P`, `Read-Host`, `-Confirm` y equivalentes. No abrir una consola independiente ni dejar una abierta con `cmd /k`. Ejecutar los comandos directamente en la terminal, con `-NoProfile -NonInteractive` para los procesos de PowerShell que se lancen.
- Usar plazos de ejecución, verificar el código de salida y terminar los procesos iniciados si se bloquean. La prueba gráfica automatizada del IDE es válida porque no espera intervención del usuario.

## Arquitectura y organización

- IDE: C# .NET 11, `net11.0-windows`, WinForms y `WinExe`. No aplicar Native AOT al IDE ni cambiar la tecnología de la interfaz sin autorización.
- Compilador: C# .NET 11 con integración real de LLVM. Flujo previsto: fuente VB6 → lexer → parser y AST → semántica y tipos → LLVM IR → objeto COFF → enlace con el runtime → PE. No traducir VB6 a C# ni utilizar VB6 o TwinBASIC como compiladores externos.
- Runtime: C++ nativo, compilado para Win32 y x64 y enlazado con objetos de la misma arquitectura. Los programas producidos deben ser PE32 x86 o PE32+ x64 independientes de .NET y del CLR. El IDE y el compilador sí pueden depender de .NET 11. No cambiar estas decisiones sin autorización.
- Mantener en la raíz únicamente la solución, la configuración global y la documentación principal. Ubicar fuentes en `src/`, pruebas en `tests/`, muestras VB6 en `samples/`, documentación en `docs/` y publicaciones en `dist/`. Usar `.tmp/` o el directorio temporal del sistema para experimentos; no guardar artefactos generados junto al código.
- Usar los cuatro scripts de `scripts/`; corregirlos en su ubicación, sin crear variantes ni pedir entrada interactiva. Las rutas pueden contener espacios.
- Trabajar en tareas pequeñas. Revisar dependencias e historial antes de borrar, mover o consolidar código; preservar cambios ajenos, reutilizar la lógica existente y evitar tocar componentes no relacionados.
- No crear stubs que devuelvan éxito simulado, ni fabricar o copiar binarios como salida del producto. Verificar códigos de salida con procesos terminados, ventana del IDE y, para los PE del compilador, arquitectura, importaciones y resultados de ejecución.
- Después de cada modificación, compilar y ejecutar las pruebas pertinentes; registrar regresiones y limitaciones en `docs/STATUS.md`.
