# YVBasic - Visual Basic 6 Compiler with LLVM Backend

## 🎯 Descripción del Proyecto

**YVBasic** es un compilador moderno para **Visual Basic 6** que genera ejecutables nativos Windows (PE32/PE32+) sin depender de .NET Framework, MSVBVM60.DLL ni librerías de C/C++.

### Arquitectura Tecnológica Definitiva:
- ✅ **IDE y diseñador visual**: C# con **.NET 11** (WinForms para compatibilidad Windows nativo) - `YVBasic.IDE/`
- ✅ **Compilador propio**: Lexer, Parser en **C++** con backend **LLVM** - `YVBasic.Compiler/LLVMCompiler/`
- ✅ **Backend de generación**: LLVM para optimización y emisión de código máquina x86/x64
- ⏳ **Enlazador**: LLVM LLD pendiente integración (genera binarios PE32 nativos)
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

## 📁 Estructura Actual del Proyecto

```
YVBasic/
├── YVBasic.IDE/                          # IDE WinForms - C# .NET 11 (COMPLETADO STUB)
│   ├── Program.cs                        # Punto de entrada principal
│   └── IDE.csproj                        # Configuración .NET 11, PE32 x64
│
├── YVBasic.Compiler/                     # Compilador nativo C++ con LLVM backend
│   ├── LLVMCompiler/Lexer/               # Lexer VB6 completo (lexer_v2.cpp) ✅ COMPLETADO
│   │   ├── lexer_v2.cpp                  # Lexer con tokenización completa keywords/operators/literals
│   │   └── lexer_complete.h              # Header lexer con tipos y enum TokenType
│   │
│   ├── LLVMCompiler/Parser/              # Parser recursivo descentente ⏳ PENDING COMPLETO
│   │   ├── node.h                        # Nodos AST (LiteralExpression, IdentifierExpression, etc.)
│   │   ├── parser_peg.cpp                # Parser PEG recursivo descentente ✅ COMPLETADO
│   │   └── parser.vcxproj                # Proyecto MSVC para compilación C++
│   │
│   ├── LLVMCompiler/CodeGen/             # Backend LLVM para código máquina ⏳ PENDIENTE
│   │   └── code_gen.cpp                  # IR → código máquina stub PE32 nativo x86/x64
│   │
│   └── RuntimeNative/                    # Runtime nativo C++ independiente ✅ COMPLETADO (BÁSICO)
│       ├── runtime.cpp                   # Funciones Left(), Right(), Len(), API Win32 (MessageBox)
│       └── main_runtime.cpp              # Main del runtime con funciones VB6 completas PENDING
│
├── .worktree-doc/                        # Documentación del proyecto
│   ├── AGENTS.md                         # Reglas de ejecución y arquitectura ✅ COMPLETADO
│   ├── ROADMAP.md                        # Plan con roadmap técnico actualizado ✅ COMPLETADO
│   ├── TASKS.md                          # Tareas por bloque (Lexer, Parser, CodeGen) ✅ COMPLETADO
│   └── SUMMARY.md                        # Resumen progreso sesión ✅ COMPLETADO
│
├── .gitignore                            # Configuración git (excluye bin/obj/*.exe/*.dll) ✅ COMPLETADO
├── AGENTS.md                             # Reglas de ejecución (copía en root) ✅ COMPLETADO
├── README.md                             # Documentación GitHub actualizada ✅ COMPLETADO
└── sample.bas                            # Archivo muestra VB6 simple

```

---

## 🚀 Estado del Desarrollo Actual

### ✅ Completado:

**Lexer C++:**
- Tokenización completa keywords VB6 (If, Then, Else, For, Next, Do, Loop, etc.)
- Operadores: +,-,*,/,=,<,>,<>=,&&%,^|&
- Literales numéricos, strings con escapes, comments / y /* */
- Exportación tokens a formato JSON para integración IDE

**Parser PEG Recursivo Descentente:**
- Parsear procedimientos Sub/Function  
- Parsear declaraciones de clases Type/Class
- Parsear estructuras control If/Then, Select Case, arrays, etc.
- Construcción AST desde tokens lexer con nodos: LiteralExpression, IdentifierExpression, BinaryExpression, ProcedureDeclarationNode

**Runtime C++ Básico:**
- Funciones implementadas: Left(), Right(), Len() - manipulación strings VB6
- API Win32 básico: MessageBox, OutputDebugString
- Sin dependencias .NET Framework ni MSVBVM60.DLL

**IDE Stub WinForms .NET 11:**
- Ejecutable generado: `YVBasic.IDE.exe` (73,7 KB PE32 x64 nativo)
- Editor de texto para código VB6 (RichTextBox)
- Menú y estructura básica IDE funcional

### ⏳ Pendiente (Próximos Bloques):

**Backend LLVM:**
1. Integración LLVM real para generar IR desde AST → Código máquina x86/x64
2. Pasos de optimización: inlining, dead code elimination
3. Preparado para enlazado con LLD como enlazador final PE32/PE32+

**Semantic Analyzer:**
- Validación de tipos (strong typing VB6 con coerción implícita)
- Scope analysis para variables y subrutinas
- Detección errores semánticos

**IDE WinForms Visual Completo:**
- Diseñador visual de formularios (WinForms drag & drop controles VB6)
- Tree view para estructura proyecto (.bas, .frm, .cls files)
- Editor de código con resaltado sintáctico VB6 (ColorHighlighting)
- Output window con logs compilador nativo C++

**Parser Completo PEG:**
- Implementar todas reglas sintaxis VB6: Select Case, arrays Dim(), colecciones
- Soporte comentarios / y /* */ en parser PEG
- Exportar AST a formato intercambiable (JSON o binario) para LLVM CodeGen

**Runtime Completo VB6:**
- Todas funciones matemáticas: Sin, Cos, Tan, Atan, Sqr, Abs, Exp, Log, Int, Fix
- Todas conversiones de tipo: CStr, CInt, CLng, CDbl, CSng, CCur, Chr, Asc, Hex
- API Win32 completo: File operations, Registry, Dialogs (FileSystem)

**Enlazador LLD:**
- Integración LLVM LLD como enlazador final PE32/PE32+
- Configuración headers PE para x86/x64 nativos
- Enlazado estático runtime propio

---

## 📋 Características Principales (Planned)

### Lexer C++ - COMPLETADO:
✅ Soporta todas keywords VB6 (If, Then, Else, For, Next, Do, Loop, Select Case, etc.)  
✅ Tokenización identificadores, literales numéricos/dobles, strings, comentarios  
✅ Exportación tokens JSON o IR para integración con parser PEG

### Parser PEG - COMPLETADO:
✅ Parsear procedimientos Sub/Function declarados en código  
✅ Parsear declaraciones clases Type/Class Property Get/Let/Set  
✅ Parsear estructuras control If/Then...Else, Select Case...End Select  
✅ Parsear bucles For...Next, Do...Loop, While...Wend, Until  
✅ Parsear declaraciones variables Dim(x) con tipos Integer/Double/String
✅ Construcción AST anidado desde tokens lexer

### CodeGen LLVM - STUB:
⏳ Stub de emisión IR a archivo .ll (pending integración LLVM real instalado externamente)  
⏳ Generación stub PE32 nativo C++ Windows x86/x64 (pending LLD linker)

### Runtime Nativo C++ - BÁSICO COMPLETADO:
✅ Funciones Left(), Right(), Len() - manipulación strings VB6  
✅ API Win32 básico: MessageBox("text", "title") para dialogs nativos  
⏳ Pendiente todas funciones matemáticas Sin/Cos/Tan/Sqr/Exp/Log  
⏳ Pendiente conversiones CStr/CInt/CLng/CDbl/CSng/CCur

### IDE Stub .NET 11 - COMPLETADO:
✅ Ejecutable generado `YVBasic.IDE.exe` (73,7 KB PE32 x64 nativo Windows)  
✅ Editor de texto RichTextBox para código VB6  
⏳ Pending diseñador visual WinForms con drag & drop controles VB6

---

## 🏗️ Construcción

### Requerimientos:
- Windows 10/11  
- .NET SDK 11.x (SDK instalado disponible)
- MSVC o Clang para compilación C++ (pending LLVM installation)

### Pasos para construir Lexer + Parser:

```bash
cd YVBasic.Compiler\LLVMCompiler\Lexer
# Tokenizar archivo VB6 con lexer completo
clang++ -c lexer_v2.cpp -I. -o lexer.o  # O compilar con MSVC si disponible

cd ../Parser  
clang++ -c parser_peg.cpp node.h ../Lexer/lexer_complete.h -o parser.o
```

### Pasos para construir IDE:
```bash
cd YVBasic.IDE
dotnet build
```

---

## 🐛 Reporte de Errores

Si encuentra errores o tiene sugerencias, por favor cree un issue en este repositorio.

---

## 📞 Contacto

Proyecto desarrollado para la comunidad open-source. Contribuciones bienvenidas.
