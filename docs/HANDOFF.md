# Continuidad

La solución activa compila el IDE WinForms, las bibliotecas C# parciales y el runtime C++ probado. El IDE de `dist/IDE/Release` abre su ventana y pasa la prueba de controles. No hay todavía un compilador VB6 a PE. Consulta [`STATUS.md`](STATUS.md) para resultados y limitaciones.

Puntos de recuperación: `76fdf10` conserva las fuentes y experimentos antes de la primera limpieza; `recovery/pre-estabilizacion` (`f1fc3aa`) conserva el estado de trabajo anterior a esta estabilización. Para consultar una versión anterior, usa `git show <revisión>:<ruta>`; no restaures en bloque sobre trabajo vigente.

Desde la raíz, en Windows con PowerShell 7.4 o posterior:

```powershell
dotnet --list-sdks
pwsh -NoProfile -File ./scripts/clean.ps1
pwsh -NoProfile -File ./scripts/build.ps1 -Configuration Release
pwsh -NoProfile -File ./scripts/publish.ps1 -Configuration Release
pwsh -NoProfile -File ./scripts/test.ps1 -Configuration Release -SmokeIde
```

Los scripts admiten invocación por ruta absoluta desde otro directorio. Omite `-SmokeIde` si no hay escritorio interactivo. La prueba UI necesita la publicación instalada en `dist/IDE/Release` y el .NET Desktop Runtime 11 x64. La solución completa usa MSBuild de Visual Studio; `dotnet build` de la solución no carga los proyectos `.vcxproj`.

**Siguiente tarea: YVB-001** de [`TASKS.md`](TASKS.md). Trabaja primero en el lexer C# y sus pruebas. Conserva la arquitectura de [`ARCHITECTURE.md`](ARCHITECTURE.md), respeta los límites de [`AGENTS.md`](../AGENTS.md) y no uses `src/legacy` como dependencia activa.
