# ROADMAP DE DESARROLLO - YVBasic

## Arquitectura Definitiva (Versión 2.0)

### Stack Tecnológico

**Frontend / IDE:**
- Lenguaje: C# .NET 11 LTS
- Framework: WinForms (para compatibilidad Windows nativo)
- Editor de código con resaltado sintáctico VB6

**Motor de Compilación:**
- Lexer y Parser: Implementación en C++ (no en C#)
- Análisis semántico: C++ 
- Representación intermedia: AST, IR propio (no IL .NET)
- Backend: LLVM 18+ con passes de optimización

**Runtime:**
- Runtime nativo C++ que emula el comportamiento de MSVBVM60.DLL
- Compatibilidad API Win32, COM/OLE
- Enlazado estático con librerías runtime
- Sin dependencia de .NET Framework ni Visual C++ Redistributable

**Enlazador:**
- LLVM LLD para generación de binarios PE32 (x86) y PE32+ (x64)
- Generación de ejecutables nativos Windows (.exe)

**Estructura del Proyecto:**

```
YVBasic/
├── YVBasic.IDE/              # IDE WinForms - C# .NET 11
│   ├── WinFormsApp.csproj    # Proyecto del IDE
│   ├── Forms/                # Diseñadores de formularios
│   ├── Editor/               # Editor de código
│   └── UI/                   # Componentes visuales
│
├── YVBasic.Compiler/         # Compilador nativo - C++
│   ├── LLVMCompiler/         # Implementación con LLVM
│   │   ├── Lexer/           # Lexer en C++
│   │   ├── Parser/          # Parser (PEG o recursive descent)
│   │   ├── Semantic/        # Análisis semántico
│   │   ├── CodeGen/         # Backend LLVM
│   │   └── Linker/          # Enlazado con LLD
│   ├── RuntimeNative/        # Runtime C++ independiente
│   │   └── runtime.lib       # Librería estática del runtime
│   └── YVBasic.Compiler.csproj  # Proyecto .NET que llama al compilador C++
│
├── YVBasic.Runtime/         # Bridge entre .NET y Runtime nativo (opcional)
│   └── DllImport de funciones runtime
│
└── YVBasic.Parser.Ast/      # AST compartido (interfaz, no implementación)
    └── YVBasic.Parser.Ast.csproj

```

### Fases de Desarrollo

#### Fase 1: Lexer y Parser (C++)
- [x] Lexer básico en C++ (ya implementado parcialmente)
- [ ] Parseador completo para VB6:
  - Tokens: keywords, identifiers, operators, literals
  - Sintaxis completa: procedimientos, estructuras condicionales, bucles
  - Manejo de arrays, matrices multidimensionales, colecciones
- [ ] Parser con errores tolerantes y recuperación

#### Fase 2: Análisis Semántico (C++)
- [ ] Validación de tipos
- [ ] Scope analysis para variables y subrutinas
- [ ] Detección de errores semánticos
- [ ] Declaraciones de módulo/clase

#### Fase 3: Backend LLVM
- [ ] Generación de IR a partir del AST
- [ ] Optimizaciones (inlining, dead code elimination, etc.)
- [ ] Emisión de código máquina x86/x64
- [ ] Enlazado con LLD

#### Fase 4: Runtime Nativo
- [ ] Implementar funciones estándar VB6:
  - Instrucciones: Let, Erase, Kill, Rename, SavePicture, LoadPicture
  - Funciones matemáticas: Sin, Cos, Tan, Atan, Sqr, Abs, Exp, Log
  - Conversión de tipos: CStr, CInt, CLng, CDbl, CSng, CCur
  - Arrays, matrices, colecciones (Collection, List)
- [ ] API Win32 básica: FileSystem, Registry, Dialogs
- [ ] COM/OLE: Creación y uso de objetos ActiveX
- [ ] Enlazado estático del runtime

#### Fase 5: IDE en C# .NET 11
- [ ] Editor de código con resaltado VB6
- [ ] Diseñador de formularios visual (Drag & Drop)
- [ ] Tree view para estructura de proyecto
- [ ] Output window con logs del compilador
- [ ] Debugger básico

#### Fase 6: Integración y Pruebas
- [ ] Pruebas de compatibilidad VB6 clásica
- [ ] Documentación de limitaciones 32/64 bits
- [ ] Generación de binarios PE para x86 y x64

### Limitaciones de Compatibilidad (Notas Importantes)

#### Diferencias entre x86 y x64:

1. **API Win32:**
   - En x64, ciertas API no están disponibles (ejemplo: `CreateWindowEx` con algunos parámetros)
   - Se requiere mapeo de funciones para compatibilidad
   - Algunos drivers solo existen en x86

2. **COM/ActiveX 32 bits:**
   - Control ActiveX de VB antiguo (x86) NO funciona nativamente en x64
   - Requiere emulación mediante Wine/procesos x86
   - Se documentarán controladores por arquitecturas

3. **DLLs nativos Windows:**
   - `msvbvm60.dll` no se enlaza (runtime propio)
   - Algunas DLLs del sistema requieren arquitectura específica

4. **Tipos de datos:**
   - Long en VB6 es 32-bit signed en x86, puede requerir tratamiento diferente en x64
   - Double mantiene la misma representación IEEE 754

### Documentación de Limitaciones: `docs/LIMITATIONS.md`

Se creará una documentación exhaustiva de:
- Listado completo de ActiveX controls por arquitectura
- Mapeo de API por versión de Windows
- Diferencias de compilación para cada objetivo

---

## Próximo paso: Implementar lexer/parser en C++ con LLVM integration
