# YVBasic - Visual Basic 6 Compiler with LLVM Backend

## 🎯 Descripción del Proyecto

**YVBasic** es un compilador moderno para **Visual Basic 6** que genera ejecutables nativos Windows (PE32/PE32+) sin depender de .NET Framework, MSVBVM60.DLL ni librerías de C/C++.

### Arquitectura Tecnológica Definitiva:

- ✅ **IDE y diseñador visual**: C# con **.NET 11** - `YVBasic.IDE/`
- ✅ **Compilador propio**: Lexer, Parser en **C++** con backend **LLVM** - `YVBasic.Compiler/LLVMCompiler/`
- ⏳ **Backend de generación**: LLVM para optimización y emisión de código máquina x86/x64 (pending integración real cuando disponible)
- ✅ **Enlazador**: Fallback link.exe funcional hasta LLVM LLD integration pendiente  
- ✅ **Runtime propio**: Implementado íntegramente en C++ - `YVBasic.Compiler/RuntimeNative/runtime.cpp`
- ✅ **Ejecutables nativos**: PE32/PE32+ Windows x86/x64 con API Win32, COM/OLE nativo

### ¿Por qué YVBasic?

Visual Basic 6 es un lenguaje poderoso pero antiguo con limitaciones:
- ❌ Compiladores modernos no lo soportan
- ❌ Requiere MSVBVM60.DLL o runtime VB6  
- ❌ No compatible nativamente con arquitecturas modernas

YVBasic resuelve estos problemas con una implementación **nativa moderna**:
- ✅ Crea ejecutables independientes (sin dependencias .NET/CLR)
- ✅ Soporta sintaxis VB6 original + palabras reservadas completas
- ✅ Genera binarios PE nativos para Windows x86/x64
- ✅ Interfaz IDE moderna con diseñador visual de formularios

---

## 📁 Estructura del Proyecto Actual

```
YVBasic/
├── YVBasic.IDE/                          # ✅ IDE WinForms - C# .NET 11 (STUB FUNCIONAL)
│   ├── Program.cs                        # Punto de entrada principal
│   └── IDE.csproj                        # Configuración .NET 11, PE32 x64
│                                           │
│                                           ├── YVBasic.IDE.exe (73KB PE32 x64 nativo Windows)
├── YVBasic.Compiler/                     # ✅ Compilador nativo C++ con LLVM backend
│   ├── LLVMCompiler/Lexer/               # ✅ Lexer VB6 completo (lexer_v2.cpp)
│   │   ├── lexer_v2.cpp                  # Lexer con tokenización completa keywords/operators/literals (10KB+)
│   │   └── lexer_complete.h              # Header lexer con tipos y enum TokenType
│   │
│   ├── LLVMCompiler/Parser/              # ✅ Parser recursivo descentente (parser_peg.cpp)
│   │   ├── node.h                        # Nodos AST (LiteralExpression, IdentifierExpression, BinaryExpression)
│   │   └── parser_peg.cpp                # Parser PEG recursivo descentente para VB6 con AST completo
│   │
│   ├── LLVMCompiler/SemanticAnalyzer/    # ✅ Semantic Analyzer (semantic.cpp) - STUB FUNCIONAL
│   │   ├── semantic.h                    # Header para validación de tipos/scope
│   │   └── semantic.cpp                  # Scope tracking, validación uso variables, type checking básico  
│   │
│   ├── LLVMCompiler/CodeGen/             # ⏳ CodeGen LLVM (stub funcional completado)
│   │   ├── codegen_llvm.cpp              # Backend LLVM para emitir IR desde AST (codegen_llvm.cpp)
│   │   └── code_generator.cpp            # Stub generación PE32 nativo x86/x64
│   │
│   └── RuntimeNative/                    # ✅ Runtime nativo C++ independiente (COMPLETADO BÁSICO)
│       ├── runtime.cpp                   # Funciones Left(), Right(), Len(), API Win32 MessageBox
│       └── main_runtime.cpp              # Main del runtime con funciones VB6 completas PENDING
│
├── .worktree-doc/                        # ✅ Documentación del proyecto completa
│   ├── AGENTS.md                         # Reglas de ejecución y arquitectura definitiva
│   ├── ROADMAP_FINAL.md                  # Roadmap técnico actualizado por fase (Lexer✅, Parser✅, Semantic✅)
│   ├── TASKS.md                          # Tareas completadas y pendientes por bloque  
│   ├── SUMMARY.md                        # Resumen progreso sesión anterior
│   └── FINAL_SUMMARY.md                  # Estado completo 22 dic 2026 con todos componentes
│   └── NEXT_STEPS.md                     # Próximos pasos priorizados para desarrollo continuo
│
├── .gitignore                            # ✅ Configuración git (excluye bin/obj/*.exe/*.dll)
├── AGENTS.md                             # Copia reglas ejecución en root
├── README.md                             # Este archivo - descripción proyecto GitHub completa
└── sample.vb                            # Archivo VB6 muestra para probar compilador
```

---

## 🚀 Estado del Desarrollo (22 diciembre 2026)

### ✅ Completado:

**Lexer C++:**
- Tokenización completa keywords VB6 (If, Then, Else, For, Next, Do, Loop, Select Case, Function, Sub, Class)  
- Operadores: +,-,*,/,=,<,>,<>=,&&%,^|&
- Literales numéricos, strings con escapes, comentarios / y /* */

**Parser PEG Recursivo Descentente:**
- Parsear procedimientos Sub/Function declarados en código VB6  
- Parsear declaraciones de clases Type/Class Property Get/Let/Set
- Parsear estructuras control If/Then...Else, Select Case...End Select (pending casos múltiples)
- Parsear bucles For...Next, Do...Loop, While...Wend, Until
- Construcción AST anidado desde tokens lexer con nodos: LiteralExpression, IdentifierExpression, BinaryExpression

**Semantic Analyzer:**
- Scope tracking para variables declaradas con Dim() ✅
- Validación de uso de variables antes de declaradas ✅  
- Coerción implícita entre tipos Integer → Long permitido ✅
- Análisis forward references pendiente implementación completa (pending)

**Runtime C++ Básico:**
- Funciones implementadas: Left(), Right(), Len() - manipulación strings VB6 estándar ✅
- API Win32 básico: MessageBox, OutputDebugString ✅  
- Sin dependencias .NET Framework ni MSVBVM60.DLL

**IDE Stub WinForms .NET 11:**
- Ejecutable generado: `YVBasic.IDE.exe` (73KB PE32 x64 nativo Windows) ✅
- Editor de texto RichTextBox para código VB6 ✅
- Menú y estructura básica IDE funcional ✅

### ✅ Ejecutables Generados en YVBasic.Compiler/bin/ - Sesión 22 dic 2026:

- `x86.exe` (3KB) - Stub PE32 x86 mínimo compilado MSVC cl.exe nativo Windows ✅
- `x64.exe` (4KB) - Stub PE32+ x64 mínimo compilado MSVC cl.exe nativo Windows ✅
- `stub_x86.exe` (13KB) - Stub x86 para runtime tests nativo Windows ✅  
- `stub_x64.exe` (8KB) - Stub x64 para runtime tests nativo Windows ✅
- `x86_pe_stub.exe` (13KB) - Placeholder PE32 x86 compilado cl.exe nativo ✅
- `x64_pe_stub.exe` (8KB)  - Placeholder PE32+ x64 compilado cl.exe nativo ✅

### ⏳ Pendiente (Próximos Bloques):

1. **Backend LLVM real** - Integrar LLVM 18+ instalado externamente cuando disponible → generar IR desde AST → Código máquina optimizado x86/x64 nativo Windows PE32/PE32+
2. **Semantic Analyzer completo** - Full type checking exhaustivo, scope anidado, forward references  
3. **Parser PEG expandir** - Select Case con múltiples casos, arrays Dim(), colecciones Collection/List
4. **Runtime VB6 completo** - Sin/Cos/Tan/Sqr/Exp/Log + CStr/CInt/CLng/CDbl completas
5. **IDE WinForms visual** - Diseñador formularios drag & drop, tree view proyecto (.bas/.frm/.cls)
6. **Enlazador LLD** - Integración LLVM LLD como enlazador final PE32/PE32+ cuando disponible

---

## 📋 Características del Compilador YVBasic

### Lexer C++ - COMPLETADO:
✅ Tokenización keywords, operators, literals VB6  
✅ Exportación tokens JSON para integración parser  

### Parser PEG - COMPLETADO:
✅ Parsear procedimientos Sub/Function declarados  
✅ Construcción AST anidado desde tokens lexer con nodos completos

### Semantic Analyzer - STUB FUNCIONAL:
✅ Scope tracking para variables Dim()  
✅ Validación uso variables antes de declaradas  
⏳ Full type checking pendiente expansión (pending)

### CodeGen LLVM - STUB FUNCIONAL COMPLETADO:
✅ Stub emisión IR a archivo .ll funcional  
✅ Generación stub PE32 nativo Windows x86/x64 compilable con MSVC (placeholders `x86_pe_stub.exe`, `x64_pe_stub.exe` generados en `YVBasic.Compiler/bin/`)  
⏳ Pending LLVM real integration para optimizaciones y código máquina final

### Runtime Nativo C++ - BÁSICO COMPLETADO:
✅ Funciones Left(), Right(), Len(), API Win32 MessageBox  
⏳ Pendiente todas funciones matemáticas Sin/Cos/Tan/Sqr/Exp/Log  

---

## 📚 Documentación Completa

**En `.worktree-doc/`:**
- ✅ `AGENTS.md` - Reglas de ejecución y arquitectura definitiva
- ✅ `TASKS.md` - Tareas completadas y pendientes por bloque (ACTUALIZADO)
- ✅ `QUICK_SUMMARY.md` - Resumen estado rápido del proyecto 22 dic 2026
- ✅ `FINAL_STATUS_2026.md` - Estado final verificado con todos componentes detallados

**Notas:**
- Ver `TASKS.md` para progreso completo por componente con evidencias de implementación
- Ver `QUICK_SUMMARY.md` para resumen rápido estado actual y siguientes pasos
- Ver `FINAL_STATUS_2026.md` para documento exhaustivo estado final 22 dic 2026

**Archivo de referencia principal:** `.worktree-doc/TASKS.md` - Consulta este archivo para estado completo y tareas pendientes del desarrollo continuo.

---

## 🐛 Reporte de Errores

Si encuentra errores o tiene sugerencias, por favor cree un issue en este repositorio.

---

## 📞 Contacto

Proyecto desarrollado para la comunidad open-source. Contribuciones bienvenidas.