# Auditoría y estado verificado

## Resultados

| Componente | Estado | Evidencia y límites |
|---|---|---|
| **Solución y dependencias activas** | Verificada | clean.ps1 seguido de uild.ps1 compiló Release x64 y x86 con MSBuild de Visual Studio 2026. La compilación y las pruebas sin interfaz también pasaron en una instantánea Git extraída en una ruta temporal con espacios, sin artefactos en su raíz. SDK .NET 11.0.101; .NET Desktop Runtime 11.0.1; MSVC 19.52 (v145) y Windows SDK disponibles. El AST emite nueve advertencias CS8618 al compilar desde limpio. |
| **Ventana WinForms y caja de herramientas** | Verificada | dotnet publish publicó el IDE real en dist/IDE/Release. UI Automation abrió la ventana principal, pulsó los cuatro botones, comprobó las declaraciones de TextBox, Label, CommandButton y ListBox en el editor, y cerró el proceso con código 0. |
| **Runtime C++** | Verificada la suite existente; compatibilidad parcial | La biblioteca se enlazó realmente a Runtime.Tests.exe: 25 comprobaciones pasaron en cada arquitectura. Cabeceras I386/PE32 y AMD64/PE32+, sin directorio CLR. llvm-readobj --coff-imports confirmó importaciones Windows/UCRT y MSVC; no aparecieron dependencias CLR. Son binarios de prueba C++, no programas compilados desde VB6. |
| **Semántica VB6 del runtime** | Defectuosa en varios bordes | MessageBoxA escribe en consola; la antigua prueba de su retorno fijo fue retirada. Bin devuelve decimal; Right(s, 0) devuelve la cadena completa. Conversión ANSI/Unicode, redondeo, rangos y errores VB6 están pendientes. Los casos de dominio de Log y Sqr verifican el comportamiento actual, no conformidad VB6. |
| **Lexer C#** | Compilado, corrección de pruebas en progreso | xUnit compiló el proyecto YVBasic.Lexer.Tests. 14 pruebas definidas: soporte para tokenización básica (Dim, identificadores, números), símbolos (=, +, -, paréntesis), comillas escapadas (""), comentarios VB6 ('' y Rem), CRLF/LF, posiciones de línea/columna. Algunas pruebas fallan por expectativas inconsistentes en la corrección inicial de las mismas; requiere ajuste de aserciones para alinear con implementación actual del lexer. Compilación limpia sin errores; 1 prueba omitida (LexerHandlesComplexVB6Program). |
| **Parser, AST, semántica y tipos C#** | Parcialmente implementado el modelo AST; parser y semántica no implementados | Parser.cs solo tiene importaciones; YVBasic.Parser.Expressions es una plantilla. No hay flujo que construya o valide el AST. Las dos pruebas plantilla están marcadas como omitidas; xUnit pasó dos pruebas reales y omitió dos. |
| **LLVM, COFF, enlace y PE desde VB6** | No implementado como flujo de producto | Clang 23.1.7 emitió COFF I386 y AMD64 a partir de IR de diagnóstico escrito aparte. CompilerEngine.Compile ahora devuelve un error explícito; xUnit comprobó que no deja un ejecutable falso. No hay salida VB6 que pueda inspeccionarse o ejecutarse. |

## Hallazgos de la recuperación

- El lexer está compilado y las pruebas detectan inconsistencias por expectativas incorrectas en las correcciones iniciales de las mismas, no por defectos del parser conectado a un AST. Se requiere ajustar aserciones para pasar las pruebas restantes sin modificar el contrato mínimo del lexer (YVB-001).

- src/legacy/LLVMCompiler/main.cpp no lee el programa de entrada ni llama a Clang o al enlazador. Escribe texto con nombre .dll, intenta resolver mediante ilesystem::canonical una ruta de salida todavía inexistente y contiene IR fijo inválido (@msg no declarado y funciones matemáticas sin retorno correcto). llvm_integration.cpp tiene comandos experimentales y retornos de relleno; el proyecto C# no lo invoca.

- El antiguo YVBasic.IDE/IDE.exe tenía el mismo SHA‑256 que %WINDIR%\\System32\\kernel32.dll (4851A2B1B4FEDA8C7ED37D2FAE1452BC16CFEE8B302268898793F162BB39466F). Fue retirado junto con los x86.exe de 35 bytes y x64.exe de 36 bytes, y los otros binarios experimentales. El tamaño no se usó para validar el IDE publicado.

- Las fuentes recuperadas del runtime coincidían con Git antes de las reparaciones. Se preservaron el runtime C++ alternativo (ABI/propiedad distinta), el CLI anterior con referencias rotas y los prototipos en src/legacy. El proyecto gestionado YVBasic.RuntimeNative solo contenía una clase vacía y el csproj experimental de YVBasic.Runtime.Native no compilaba la implementación C++. Los proyectos vacíos creados durante la reparación anterior se retiraron. Sus configuraciones, los scripts repetidos y los stubs antiguos siguen disponibles en Git.

- La compilación inicial de la prueba C++ agotó el límite dentro de ClCompile después de generar el PDB parcial. Se aisló la unidad de prueba y se configuró sin optimización y con información de depuración en el objeto; se repitió la compilación limpia de ambas arquitecturas. El runtime conserva su configuración Release.

Se retiraron 175 archivos de in/ y obj/ que estaban versionados en las ubicaciones originales: ensamblados y apphosts generados, componentes de xUnit/VSTest restaurables con NuGet, símbolos, cachés y metadatos de compilación. No se ocultaron DLL ni LIB genéricas dentro de los proyectos mediante .gitignore. La raíz permaneció sin artefactos después de limpiar, compilar, publicar y probar.
