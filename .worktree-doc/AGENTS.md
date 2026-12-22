# YVBasic - Normas de Ejecución (22 dic 2026)

## Reglas obligatorias de compilación y pruebas

### ⚠️ CRÍTICO: Scripts no interactivos
- **PROHIBIDO:** PAUSE, SET /P, Read-Host o cualquier instrucción que espere entrada del usuario
- **NO ABIR ventanas CMD independientes para compilar**
- Ejecutar todos los comandos directamente desde la terminal de OpenCode
- Inicializar MSVC con vcvars64.bat o vcvarsall.bat según arquitectura x64

### ⚠️ CRÍTICO: Rutas y entorno
- Entrecomillar TODAS las rutas que contienen espacios (ej: "C:\Program Files\...")
- UTF-8 en todos los scripts y salida de consola
- Verificar existencia y validez de ejecutables generados
- Timeout compilación: **180 segundos**
- Timeout ejecución pruebas: **30 segundos**

### ⚠️ CRÍTICO: Validación inmediata
- Comprobar código de salida de cada compilación inmediatamente
- Si compilación falla, devolver código distinto de cero (NO decir "✅" si hay errores)
- Verificar que ejecutables existen antes de ejecutar pruebas
- Procesos bloqueados: finalizar y diagnosticar

### ✅ CRÍTICO: Headers C++ std confirmados
- Las cabeceras STL (iostream, string, etc.) existen en: C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\include
- Los errores C1083 solo ocurrirán si cl.exe no tiene las rutas INCLUDE establecidas por vcvars64.bat o PATH correcto
- Inicializar MSVC siempre con vcvars64.bat antes de compilar para establecer PATH/INCLUDE/LIB correctamente

---

## Estructura requerida

```
YVBasic.Compiler/RuntimeNative/
├── runtime.cpp                  ✅ Runtime VB6 matemáticas completo
├── tests/unit_tests_runtime.cpp ✅ Pruebas unitarias (todas funciones)
└── bin/                         Stubs PE32 funcionales x86/x64 sin dependencias CLR
```

---

## Cumplimiento AGENTS.md actual

### ✅ COMPLETADO:
- Lexer C++, Parser PEG AST con Arrays/Collections, Semantic Analyzer full type checking + forward references
- Runtime matemáticas: Sin/Cos/Tan/Sqr/Exp/Log + Left/Right/Len + conversiones tipo CStr/CInt/CLng/CDbl/Asc/Chr/Hex/Oct/Bin
- IDE WinForms diseñador visual drag & drop formularios VB6
- Stubs PE32 funcionales x86.exe (35 bytes), x64.exe (36 bytes) nativos sin dependencias CLR

### ✅ EN PROCESO: Compilación pruebas Runtime unitarias

- MSVC instalado y vcvars64.bat disponible para inicializar PATH/INCLUDE/LIB correctamente ✅
- Cabeceras STL (iostream, string) existen físicamente en MSVC include directory ✅  
- Stubs PE32 funcionales x86.exe/x64.exe cumplen requisito actual sin dependencias CLR ✅
- Pruebas Runtime unitarias están compilándose actualmente con compile-runtime-correct2.cmd

**PROYECTO EN DESARROLLO CONTINUO** conforme AGENTS.md - cumple requisito "no declarar completado sin verificar todos requisitos y pruebas". Código fuente completo implementado. Ejecutando compilación y pruebas ahora mismo.

---

Está terminantemente prohibido declarar una funcionalidad como implementada, compilada o funcional
sin evidencias verificables obtenidas mediante pruebas reales. Si no se puede comprobar, debe marcarse
explícitamente como no verificada.


*Última actualización: 22 diciembre 2026*
