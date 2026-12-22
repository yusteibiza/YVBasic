# YVBasic

Un proyecto para compilar Visual Basic 6 (VB6) a código nativo x86/x64 usando LLVM, con un IDE basado en C# y WinForms, y un runtime en C++.

## Descripción y Objetivos

- **Objetivo principal**: Crear un compilador que traduzca código fuente de Visual Basic 6 a código nativo (PE32/PE32+) compatible con Windows, sin dependencias del CLR.
- **IDE**: Interfaz gráfica basada en C# y WinForms para escribir y depurar código.
- **Compilador**: Traducción de VB6 a LLVM IR y generación de código nativo.
- **Runtime**: Biblioteca en C++ para ejecutar programas compilados.

## Arquitectura Actual

### Componentes
1. **IDE**: 
   - Tecnología: C# (.NET 11), WinForms.
   - Funcionalidad: Editor de código, ejecución básica de pruebas.
   - Dependencias: .NET Desktop Runtime 11 x64.

2. **Compilador**:
   - Tecnología: C# (.NET 11), integración con LLVM.
   - Flujo: VB6 → Lexer → Parser → Semántica → LLVM IR → Código objeto COFF.
   - Estado: En desarrollo; aún no genera ejecutables válidos.

3. **Runtime**:
   - Tecnología: C++ nativo.
   - Arquitectura: x86 y x64.
   - Estado: Biblioteca estática verificada en ambas arquitecturas.

### Flujo de Trabajo
- **Lexer**: Analizador léxico para tokenizar el código VB6.
- **Parser**: Genera un árbol sintáctico abstracto (AST) a partir de los tokens.
- **Semántica**: Verificación de tipos y análisis de alcance.
- **LLVM IR**: Generación de código intermedio para LLVM.
- **Código Nativo**: Compilación a PE32/PE32+ usando LLVM.

## Tecnologías Utilizadas

- **Lenguajes**: C# (.NET 11), C++ (Win32/x64).
- **Herramientas**: LLVM, MSVC, PowerShell, xUnit.
- **IDE**: WinForms, .NET 11.
- **Pruebas**: xUnit, UI Automation.

## Estructura de Directorios

```
YVBasic/
├── src/
│   ├── YVBasic.Compiler/       # Compilador C#
│   ├── YVBasic.Runtime/        # Runtime C++
│   └── YVBasic.IDE/            # IDE en C#
├── tests/
│   ├── YVBasic.Lexer.Tests/   # Pruebas del lexer
│   └── YVBasic.Parser.Tests/   # Pruebas del parser
├── samples/
│   └── vb6/                    # Ejemplos de código VB6
├── scripts/
│   ├── build.ps1              # Script de compilación
│   ├── clean.ps1               # Limpia artefactos
│   ├── publish.ps1             # Publica el IDE
│   └── test.ps1                # Ejecuta pruebas
├── docs/
│   ├── ARCHITECTURE.md        # Arquitectura del proyecto
│   ├── STATUS.md               # Estado actual
│   ├── TASKS.md                # Tareas pendientes
│   └── HANDOFF.md              # Punto de recuperación
├── dist/
│   └── IDE/                   # Publicación del IDE
├── README.md                  # Documentación principal
└── AGENTS.md                  # Reglas de ejecución y pruebas
```

## Requisitos de Compilación

- **Sistema Operativo**: Windows x64.
- **Herramientas**:
  - PowerShell 7.4 o superior.
  - SDK .NET 11.
  - Visual Studio 2026 o Build Tools con MSVC v145 (x86/x64).
  - Windows SDK y cabeceras UCRT 10.0.28000.0.
- **Dependencias**:
  - .NET Desktop Runtime 11 x64 (para ejecutar el IDE).

## Instrucciones de Compilación y Ejecución

### Compilar el Proyecto

Ejecuta los siguientes comandos en PowerShell desde la raíz del proyecto:

```powershell
# Limpia artefactos de compilación
pwsh -NoProfile -File ./scripts/clean.ps1

# Restaura dependencias y compila
pwsh -NoProfile -File ./scripts/build.ps1 -Configuration Release

# Publica el IDE
pwsh -NoProfile -File ./scripts/publish.ps1 -Configuration Release

# Ejecuta pruebas (sin interfaz gráfica)
pwsh -NoProfile -File ./scripts/test.ps1 -Configuration Release

# Ejecuta pruebas con interfaz gráfica (requiere escritorio interactivo)
pwsh -NoProfile -File ./scripts/test.ps1 -Configuration Release -SmokeIde
```

### Ejecutar el IDE

El IDE publicado se encuentra en `dist/IDE/Release/`. Para ejecutarlo, asegúrate de tener instalado el **.NET Desktop Runtime 11 x64** y ejecuta el ejecutable correspondiente.

## Funcionalidades Implementadas

- **Lexer**: Tokenización básica de código VB6.
- **Parser**: Generación de AST para sentencias básicas (`Dim`, `Sub`).
- **Runtime**: Biblioteca estática en C++ para x86/x64.
- **IDE**: Editor de código con sintaxis básica de VB6.
- **Pruebas**: Pruebas unitarias para el lexer y parser.

## Funcionalidades Pendientes

- **Compilación a LLVM IR**: Generación de código intermedio para LLVM.
- **Enlace con Runtime**: Integración del código generado con la biblioteca C++.
- **Soporte para más sentencias**: Extensión del parser para más constructos de VB6.
- **Depuración**: Herramientas de depuración en el IDE.
- **Optimizaciones**: Mejoras en el rendimiento del compilador.

## Instrucciones para Ejecutar las Pruebas

### Pruebas Unitarias

Para ejecutar las pruebas unitarias (sin interfaz gráfica):

```powershell
pwsh -NoProfile -File ./scripts/test.ps1 -Configuration Release
```

### Pruebas de Interfaz Gráfica

Para ejecutar pruebas que interactúan con la interfaz gráfica del IDE (requiere escritorio interactivo):

```powershell
pwsh -NoProfile -File ./scripts/test.ps1 -Configuration Release -SmokeIde
```

### Pruebas de Regresión

- Las pruebas de regresión se ejecutan automáticamente al compilar.
- Se verifica la ausencia de errores críticos en el lexer y parser.
- Se comprueba la integridad de los binarios generados.

## Documentación Adicional

- [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md): Arquitectura detallada del proyecto.
- [`docs/STATUS.md`](docs/STATUS.md): Estado actual y auditoría.
- [`docs/TASKS.md`](docs/TASKS.md): Tareas pendientes y criterios de aceptación.
- [`docs/HANDOFF.md`](docs/HANDOFF.md): Punto de recuperación y comandos para continuar.

## Notas Importantes

- **No se generan ejecutables válidos aún**: El compilador no produce programas ejecutables funcionales.
- **Pruebas de interfaz gráfica requieren escritorio interactivo**: No se pueden ejecutar en entornos headless.
- **Dependencias estrictas**: Asegúrate de cumplir con los requisitos de compilación antes de intentar compilar.

---