# YVBasic

Proyecto de IDE y compilador para Visual Basic 6 en Windows. El IDE usa C# y WinForms sobre .NET 11. El compilador C# está en recuperación; aún no convierte programas VB6 en ejecutables. El runtime C++ tiene una primera biblioteca estática verificada en x86 y x64.

## Compilar y probar

Requisitos: Windows x64, PowerShell 7.4+, SDK .NET 11, Visual Studio 2026 o Build Tools con MSVC v145 x86/x64 y Windows SDK. El IDE publicado requiere **.NET Desktop Runtime 11 x64**. La prueba de interfaz requiere un escritorio de Windows interactivo.

```powershell
pwsh -NoProfile -File ./scripts/build.ps1
pwsh -NoProfile -File ./scripts/publish.ps1
pwsh -NoProfile -File ./scripts/test.ps1 -SmokeIde
```

La publicación queda en `dist/IDE/Release/`. Para limpiar la compilación, ejecuta `scripts/clean.ps1`; `-IncludeDistribution` elimina también la publicación del IDE.

- [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md): proyectos activos, dependencias y arquitectura prevista.
- [`docs/STATUS.md`](docs/STATUS.md): auditoría y resultados verificados.
- [`docs/TASKS.md`](docs/TASKS.md): trabajo pendiente por orden y con criterios de aceptación.
- [`docs/HANDOFF.md`](docs/HANDOFF.md): punto de recuperación y comandos de continuidad.
