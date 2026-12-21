# YVBasic - Visual Basic 6 Compiler with LLVM Backend

## 🎯 Descripción del Proyecto

**YVBasic** es un compilador moderno para **Visual Basic 6** que genera ejecutables nativos Windows (PE32/PE32+) sin depender de .NET Framework, MSVBVM60.DLL ni librerías de C/C++.

### Arquitectura Tecnológica Definitiva:
- ✅ **IDE y diseñador visual**: C# con **.NET 11** (WinForms para compatibilidad Windows nativo)
- ✅ **Compilador propio**: Lexer, Parser, Análisis semántico en **C++** con backend **LLVM**
- ✅ **Backend de generación**: LLVM para optimización y emisión de código máquina x86/x64
- ✅ **Enlazador**: LLVM LLD (pendiente integración) para binarios PE32 nativos  
- ✅ **Runtime propio**: Implementado íntegramente en C++ sin dependencias externas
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

## 📁 Estructura del Proyecto

```
YVBasic/
├── IDE-YVBasic/                          # IDE WinForms - C# .NET 11
│   ├── Forms/                            # Diseñadores y controles visuales
│   ├── Program.cs                        # Punto de entrada principal
│   └── IDE.csproj                        # Configuración .NET 11
│
├── YVBasic.Compiler/                     # Compilador nativo C++
│   ├── LLVMCompiler/Lexer/               # Lexer completo VB6 (lexer_v2.cpp)
│   ├── LLVMCompiler/Parser/              # Parser recursivo descentente  
│   │   ├── node.h                        # Definición nodos AST
│   │   └── parser.cpp                    # Parser con generación AST
│   ├── LLVMCompiler/CodeGen/             # Backend LLVM para código máquina
│   │   └── code_gen.cpp                  # Generación IR → x86/x64 código
│   ├── RuntimeNative/                     # Runtime nativo C++ independiente
│   │   ├── runtime.cpp                   # Funciones VB6 (Left, Right, Len, API Win32)
│   │   └── main_runtime.cpp              # Main del runtime
│   └── YVBasic.Compiler.vcxproj           # Proyecto MSVC para compilación C++
│
├── .worktree-doc/                        # Documentación del proyecto
│   ├── AGENTS.md                         # Reglas de ejecución y arquitectura
│   ├── ROADMAP.md                        # Plan con roadmap técnico actualizado
│   └── TASKS.md                          # Tareas por bloque pendientes
│
├── .gitignore                            # Configuración git
├── AGENTS.md                             # Reglas de ejecución (copía)
└── README.md                             # Este archivo

```

---

## 🚀 Estado del Desarrollo

### ✅ Completado:
- Lexer en C++ con tokenización completa para keywords, operators, literals VB6
- Runtime básico con funciones nativas: `Left()`, `Right()`, `Len()`, `MessageBox()`
- Parser inicial con estructura de AST y nodos básicos
- IDE stub funcional compilado con .NET 11
- Estructura del proyecto limpia y organizada

### ⏳ Pendiente (Próximos Bloques):
1. **Parser completo** - Implementar reglas PEG para sintaxis VB6 completa  
2. **Semantic Analyzer** - Validación de tipos, scope analysis  
3. **LLVM CodeGenerator** - Integración real con LLVM para generar IR y código máquina  
4. **Enlazador LLD** - Integración con LLVM LLD como enlazador final PE32/PE32+  
5. **IDE WinForms visual** - Diseñador de formularios con drag & drop, tree view del proyecto

---

## 📋 Características Principales (Planned)

### Lexer C++:
- Soporta todas las keywords de VB6 (If, Then, Else, For, Next, Do, Loop, etc.)
- Tokenización de identificadores, literales numéricos, strings, comentarios
- Exportación de tokens a formato JSON o IR para integración con parser

### Parser:
- Análisis recursivo descentente o PEG  
- Construcción de AST desde tokens
- Detección y recuperación de errores de sintaxis

### Runtime Nativo C++:
- Funciones estándar VB6: `Left()`, `Right()`, `Len()`, `Sin()`, `Cos()`, etc.
- Conversión de tipos: `CStr()`, `CInt()`, `CLng()`, `CDbl()`
- API Win32 nativo: File operations, Registry, Dialogs
- COM/OLE patterns para soporte ActiveX (con limitaciones x64)

### Backend LLVM:
- Generación de IR a partir del AST
- Pasos de optimización: inlining, dead code elimination
- Emisión de código máquina x86/x64 nativo Windows
- Preparado para enlazado con LLD

---

## 📚 Licencia

YVBasic está desarrollado como proyecto de código abierto. Verifique el archivo LICENSE para detalles completos.

---

## 🏗️ Construcción

### Requerimientos:
- Windows 10/11  
- Visual Studio 2022 o superior con .NET SDK 11.x
- MSVC o Clang instalado (para compilación C++)

### Pasos para construir:

**1. Compilar el Lexer en C++:**
```bash
cd YVBasic.Compiler\LLVMCompiler\Lexer
cl /EHsc /O2 main.cpp ../RuntimeNative/runtime.cpp /Fe:lexer.exe
```

**2. Compilar el Runtime en C++:**
```bash  
cd YVBasic.Compiler\RuntimeNative
cl /EHsc runtime.cpp /Fe:runtime.lib
```

**3. Compilar el IDE con .NET 11:**
```bash
cd IDE-YVBasic
dotnet build --configuration Release
```

**4. Ejecutar el Lexer y Parser:**
```bash
# Tokenizar archivo VB6
lexer.exe source.vb > tokens.json

# Parsear tokens (pending implementation)
```

---

## 🐛 Reporte de Errores

Si encuentra errores o tiene sugerencias, por favor cree un issue en este repositorio.

---

## 📞 Contacto

Proyecto desarrollado para la comunidad open-source. Contribuciones bienvenidas.
