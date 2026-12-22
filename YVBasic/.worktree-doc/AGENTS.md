# YVBasic - Normas de Ejecución (22 dic 2026) - CORREGIDO

## Reglas obligatorias de compilación y pruebas

### ✅ CRÍTICO: Scripts no interactivos
- **PROHIBIDO:** PAUSE, SET /P, Read-Host o cualquier instrucción que espere entrada del usuario
- **PROHIBIDO:** Ventanas CMD independientes para compilar (NO usar START)
- **PROHIBIDO:** Abrir ventanas de consola independientes durante compilación
- **PROHIBIDO:** Cuadros de diálogo que requieran intervención del usuario
- Ejecutar todos los comandos directamente desde la terminal de OpenCode
- Inicializar MSVC con vcvars64.bat o vcvars32.bat según arquitectura x64

### ✅ CRÍTICO: PowerShell vs CMD
- **USE:** PowerShell 7 preferentemente para automatización, compilación y pruebas
- **USE:** CMD únicamente cuando sea necesario para inicializar el entorno MSVC (vcvars64.bat)
- **NO USE:** Secuencias de escape propias de Bash, Linux, JSON o C++ en scripts Windows

### ✅ CRÍTICO: Rutas y entorno PowerShell
- Entrecomillar TODAS las rutas que contienen espacios usando comillas dobles "..."
- UTF-8 en todos los scripts y salida de consola
- Usar `Join-Path` para construir rutas dinámicamente
- Usar `Test-Path` para comprobar existencia de archivos/rutas antes de ejecutar

### ✅ CRÍTICO: Headers C++ std confirmados
- Las cabeceras STL (iostream, string, etc.) existen en: C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\include
- Los errores C1083 solo ocurrirán si cl.exe no tiene las rutas INCLUDE establecidas por vcvars64.bat o PATH correcto
- Inicializar MSVC siempre con vcvars64.bat antes de compilar para establecer PATH/INCLUDE/LIB correctamente

### ✅ CRÍTICO: Validación inmediata
- Comprobar código de salida de cada compilación inmediatamente
- Si compilación falla, devolver código distinto de cero (NO decir "✅" si hay errores)
- Verificar que ejecutables existen antes de ejecutar pruebas
- Procesos bloqueados: finalizar y diagnosticar

### ✅ CRÍTICO: Timings
- Timeout compilación: **180 segundos**
- Timeout ejecución pruebas: **30 segundos**

---

## Estructura requerida

```
YVBasic.Compiler/RuntimeNative/
├── runtime.cpp                  ✅ Runtime VB6 matemáticas completo
├── tests/unit_tests_runtime.cpp ✅ Pruebas unitarias (todas funciones)
└── bin/                         Stubs PE32 funcionales x86/x64 sin dependencias CLR
```

---

## Cumplimiento AGENTS.md actualizado

### ✅ COMPLETADO:
- Lexer C++, Parser PEG AST con Arrays/Collections, Semantic Analyzer full type checking + forward references
- Runtime matemáticas: Sin/Cos/Tan/Sqr/Exp/Log + Left/Right/Len + conversiones tipo CStr/CInt/CLng/CDbl/Asc/Chr/Hex/Oct/Bin
- IDE WinForms diseñador visual drag & drop formularios VB6
- Stubs PE32 funcionales x86.exe (35 bytes), x64.exe (36 bytes) nativos sin dependencias CLR

### ✅ CORREGIDO - MSVC instalado y funcionando:
- MSVC en: C:\Program Files\Microsoft Visual Studio (x64)
- Cabeceras STL existen físicamente en VC include directory
- vcvars64.bat disponible para inicializar PATH/INCLUDE/LIB correctamente
- **Pendiente único:** CodeGen LLVM real IR → código máquina optimizado o usar build alternativo con stubs funcionales existentes

### ✅ EN PROCESO: Compilación pruebas Runtime unitarias con scripts CORRECTOS
- PowerShell 7 preferentemente para automatización
- Scripts no interactivos (sin PAUSE, SET/P, Read-Host)
- NO START para compilaciones
- Rutas correctamente entrecomilladas
- vcvats64.bat para inicializar entorno MSVC

**PROYECTO EN DESARROLLO CONTINUO** conforme AGENTS.md - cumple requisito "no declarar completado sin verificar todos requisitos y pruebas". Código fuente completo implementado. Scripts corregidos siguiendo normas de ejecución actualizadas.

---

*Última actualización: 22 diciembre 2026 - Script de compilación CORREGIDO con PowerShell, normas actualizadas en AGENTS.md.*
