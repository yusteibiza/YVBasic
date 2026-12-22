# Arquitectura de YVBasic

## Estructura

| Ruta | Responsabilidad |
|---|---|
| `YVBasic.sln`, `global.json` | Solución mixta de Visual Studio; selección del SDK .NET 11. |
| `src/YVBasic.IDE` | Aplicación C# WinForms `.NET 11`, `net11.0-windows`, `WinExe`; publicación x64 dependiente de .NET Desktop Runtime 11. |
| `src/YVBasic.Compiler` | Biblioteca C# `net11.0`; lexer inicial y punto de entrada público. Todavía no emite ejecutables. |
| `src/YVBasic.Parser.Ast` | Tipos C# de AST reutilizables; el compilador aún no los consume. |
| `src/YVBasic.Parser.Expressions` | Proyecto C# reservado para expresiones; actualmente contiene una plantilla. |
| `src/YVBasic.Runtime.Native` | Runtime C++17; biblioteca estática MSVC v145 para Win32 y x64, sin CLR. |
| `src/legacy` | Fuentes históricas para consulta, fuera de la solución. Los prototipos son evidencia y material reutilizable, no dependencias. |
| `tests` | xUnit, ejecutable C++ enlazado a la biblioteca estática y prueba de interfaz WinForms. |
| `samples`, `scripts`, `docs`, `dist` | Muestras VB6, automatización, documentación y publicaciones. |

## Dependencias

La solución activa no tiene dependencias circulares: las pruebas hacen referencia a sus proyectos, y los componentes de producto se compilan por separado. El IDE podrá hacer referencia a `YVBasic.Compiler`; el compilador podrá hacer referencia al AST y a expresiones. El runtime C++ no hace referencia a ningún ensamblado .NET. La configuración de solución `x86` elige `Win32` en los proyectos C++; el IDE sigue siendo x64 en ambas configuraciones.

## Camino previsto para compilar VB6

`Fuente VB6 → lexer C# → parser C# y AST → semántica y tipos → LLVM IR → objeto COFF → enlazado con el runtime C++ → PE`

Separar el frontend del backend LLVM y los diagnósticos del IDE. El backend debe recibir entrada derivada del AST, elegir explícitamente el destino y devolver los diagnósticos y el código de salida de LLVM. El enlace debe usar objetos y runtime de la misma arquitectura. La frontera del runtime para código generado debe ser una ABI C versionable con tipos de anchura explícita y contratos de propiedad; la biblioteca C++ actual todavía no ofrece ese contrato. LLVM, el IDE y el compilador son herramientas de construcción: el programa final no puede importar el CLR ni depender de .NET.

La compatibilidad con `.vbp`, `.bas`, `.cls`, `.frm` y `.frx`, el depurador y la integración COM/OLE/ActiveX pertenecen al plan a largo plazo. Cargar componentes COM dentro del proceso requiere una arquitectura compatible con la del componente; la estrategia fuera de proceso requiere diseño y aprobación separados.
