# TASKS DE DESARROLLO - YVBasic

## Tareas Pendientes (Bloque por Bloque)

### Bloque 1: Lexer en C++ con integración LLVM

**Estado:** Inicializado (archivo Runtime.cpp existente)

**Tareas:**
- [ ] Implementar lexer completo para VB6 keywords, operators, literals
- [ ] Tokenizar estructuras: If/Then/Else, For/Next, Do/Loop, While/Wend
- [ ] Soporte arrays: Dim x(10), x(1 to 10), matrices multidimensionales
- [ ] Integración con LLVM para generar IR desde tokens

**Archivo a crear:** `YVBasic.Compiler/LLVMCompiler/Lexer/lexer.cpp`

---

### Bloque 2: Parser en C++

**Estado:** Pendiente (AST actual está en C#)

**Tareas:**
- [ ] Implementar parser recursivo descentente o PEG
- [ ] Construir AST desde tokens del lexer
- [ ] Manejar errores de sintaxis y recuperación
- [ ] Exportar AST a formato intercambiable (JSON o binario) para LLVM
- [ ] Migrar AST actual de C# a interfaz compartida

**Estructura:** `YVBasic.Compiler/LLVMCompiler/Parser/`

---

### Bloque 3: Análisis Semántico

**Estado:** No comenzado

**Tareas:**
- [ ] Validación de tipos (Strong typing con coerción implícita)
- [ ] Scope analysis para variables, subrutinas
- [ ] Detección de errores semánticos
- [ ] Módulo/clase separation handling
- [ ] Declaraciones de procedimientos y propiedades

**Estructura:** `YVBasic.Compiler/LLVMCompiler/SemanticAnalyzer/`

---

### Bloque 4: Code Generator con LLVM

**Estado:** Pendiente (actualmente stub en C# que genera IL)

**Tareas:**
- [ ] Mover lógica de generación desde C# a C++ backend LLVM
- [ ] Implementar IR builder para operaciones VB6
- [ ] Pasos de optimización: inlining, loop unrolling, DCE
- [ ] Emisión de código máquina x86/x64
- [ ] Uso de LLD como enlazador final

**Estructura:** `YVBasic.Compiler/LLVMCompiler/CodeGen/`

---

### Bloque 5: Runtime Nativo (C++)

**Estado:** Inicializado (Runtime.cpp con funciones Left, Right, Len)

**Tareas:**
- [ ] Implementar instrucciones VB6 nativas: Let, Erase, Kill, Rename, SavePicture, LoadPicture
- [ ] Funciones matemáticas: Sin, Cos, Tan, Atan, Sqr, Abs, Exp, Log
- [ ] Conversión de tipos: CStr, CInt, CLng, CDbl, CSng, CCur
- [ ] Arrays: DynArray, ReDim Preserve, arrays multidimensionales
- [ ] API Win32: File operations, Registry, Dialogs (MessageBox)
- [ ] COM/OLE: IUnknown, IClassFactory patterns para ActiveX
- [ ] Enlazado estático del runtime (runtime.lib)

**Archivo:** `YVBasic.Compiler/RuntimeNative/runtime.cpp`  
**Header:** `YVBasic.Compiler/RuntimeNative/runtime.h`

---

### Bloque 6: Enlazador LLVM LLD

**Estado:** Pendiente

**Tareas:**
- [ ] Integrar con LLD para enlazado de binarios PE32/PE32+
- [ ] Configuración de headers PE (.exe, .dll)
- [ ] Generación de ejecutables para x86 y x64
- [ ] Enlazado estático del runtime propio

---

### Bloque 7: IDE en C# .NET 11

**Estado:** Pendiente (actualmente es stub)

**Tareas:**
- [ ] Form1.cs con diseñador de formularios visual
- [ ] Editor de código con resaltado sintáctico VB6
- [ ] Tree view para estructura de proyecto (.bas, .frm, .cls)
- [ ] Output window con logs del compilador nativo C++
- [ ] Menú de File: New Project, Open, Save, Exit
- [ ] Toolbar con iconos VB6

**Estructura:** `YVBasic.IDE/Forms/`

---

### Bloque 8: Integración y Pruebas

**Estado:** No comenzado

**Tareas:**
- [ ] Crear solución `.sln` unificada para C++ y C#
- [ ] Sistema de pruebas unitarias (CMakeTests para C++, NUnit para C#)
- [ ] Tests de integración compilador-runtime
- [ ] Documentación de limitaciones x86/x64
- [ ] Validación con programas VB6 clásicos

---

## Tareas Completadas en esta Sesión

- ✅ Documentar arquitectura definitiva en AGENTS.md, ROADMAP.md, TASKS.md
- ✅ Crear `.worktree-doc` para organizar documentación
- ✅ Revisar código Runtime.cpp existente y planificar su evolución
- ⏳ **PRÓXIMO:** Implementar lexer completo en C++ con LLVM integration

---

## Notas sobre Código Existente

**Conservar por reutilización:**
- `Runtime.cpp`: Funciones Left, Right, Len útiles para API de strings
- `YVBasic.Parser.*`: Pueden migrarse a AST interfaz o eliminarse según decisión

**Eliminar:**
- `*.cs` que generan IL dinámico (desvío de arquitectura)
- Proyectos .NET que no son IDE ni bridge necesario

**Prioridad:** No borrar código sin antes validar si sirve para nueva implementación LLVM.
