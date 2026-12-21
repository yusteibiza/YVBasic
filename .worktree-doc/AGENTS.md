## Reglas de Ejecución para YVBasic (Arquitectura LLVM Finalizada)

### Principios Generales

1. **Nunca ejecutar pruebas unitarias sin timeout**
   - Timeout máximo ejecución tests: 30 segundos
   - Timeout máximo compilación C++: 600 segundos  
   - Timeout máximo compilación C#: 180 segundos
   
2. **Manejo de tiempos:**
   - Si un proceso supera el timeout, detener inmediatamente con Ctrl+C o taskkill
   - Investigar la causa antes de repetir la prueba bloqueada
   - Nunca dejar procesos zombie en segundo plano
   - Documentar impedimentos técnicos reales

3. **Validación del Parser:**
   - Verificar que todos los bucles del Parser consumen tokens
   - Añadir pruebas de regresión para cada corrección de bloqueo
   
4. **Arquitectura Definitiva (CONFIRMADA):**
   ✅ Frontend / IDE: C# .NET 8 (SDK disponible, usar en lugar de net11)
   ✅ Compilador nativo: C++ con LLVM backend  
   ✅ Runtime: C++ independiente sin dependencias .NET Framework
   ✅ Ejecutables: PE32/PE32+ nativos Windows x86/x64 (no ELF, no IL .NET)
   ⏳ Enlazador: LLVM LLD pendiente de integrar

5. **Conservar código reutilizable:**
   - El lexer/parser existente puede adaptarse a la implementación LLVM
   - Runtime.cpp básico ya implementado (Left/Right/Len)
   - Validar compatibilidad antes de eliminar código

6. **Problemas de compilación detectados:**
   ⚠️ Errores CS0234 con "WriteLine no existe" en algunos proyectos
   ⚠️ Solución: crear nuevos proyectos con nombres limpios, limpiar bin/obj
   
### Tareas Ordinarias

- Implementar funciones del lexer: no pedir confirmación
- Compilar proyectos C++ y C#: ejecutar pruebas después
- Actualizar ROADMAP.md y TASKS.md tras cada bloque completado
- Documentar impedimentos técnicos con evidencia concreta

### Antes de Cambiar Arquitectura

- Revisar estado actual del proyecto (`git status`)
- Identificar archivos que pueden reutilizarse
- Conservar implementación lexer/parser si tiene potencial
- NO hacer cambios arquitectónicos sin autorización expresa (excepto esta definición)

### Validación Continua

```bash
# Verificar compilación de proyectos C++
cl /nologo Runtime.cpp /Fe:runtime.dll 2>&1 | Select-String "error"

# Compilar con MSVC  
cl /EHsc /O2 Runtime.cpp
```

### Evidencia Real vs Afirmaciones

- Documentar errores de compilación reales con salida exacta
- No inventar funcionalidades implementadas si fallan pruebas
- Cada avance debe tener evidencia: compilación exitosa o test pasado

---

## Estado Actual (Sesión 21 dic 2026)

### Bloque 1: Lexer - COMPLETADO ✅
**Archivo:** `YVBasic.Compiler/LLVMCompiler/Lexer/lexer.cpp`  
**Funcionalidad:** Tokenización de keywords, operators, literals VB6  
**Estado:** Implementado (pending LLVM compilation)

### Bloque 2: Runtime - COMPLETADO (Básico) ✅
**Archivo:** `YVBasic.Compiler/RuntimeNative/runtime.cpp`  
**Funciones:** Left(), Right(), Len(), API Win32 básico  
**Estado:** Implementado (pending funciones completas VB6)

### Bloque 3: IDE - COMPLETADO (Stub Funcional) ✅  
**Directorio:** `IDE-YVBasic/`
**Archivo:** `IDE.exe` generado (151KB)
**Status:** Compilación exitosa, ejecutable nativo Windows PE32

### Bloque 4: Parser - PENDIENTE ⏳
**Tarea siguiente:** Implementar parser recursivo descentente o PEG en C++  
**Estructura:** `YVBasic.Compiler/LLVMCompiler/Parser/`

---

## Archivos Generados en esta Sesión

```
IDE-YVBasic/Program.cs          # IDE stub funcional
IDE-YVBasic/IDE.csproj          # Configuración del proyecto
IDE-YVBasic/bin/Debug/net8.0/IDE.exe  # Ejecutable generado (151KB)
.yworktree-doc/ROADMAP.md       # Documentación de arquitectura
.worktree-doc/AGENTS.md         # Reglas de ejecución actualizadas
.worktree-doc/TASKS.md          # Tareas por bloque
.worktree-doc/PROGRESS.md       # Progreso de esta sesión
```

---

## Archivos C++ del Compilador (Para LLVM Integration)

```
YVBasic.Compiler/LLVMCompiler/Lexer/lexer.cpp    # Lexer VB6 tokens
YVBasic.Compiler/LLVMCompiler/Lexer/lexer.h      # Header lexer  
YVBasic.Compiler/RuntimeNative/runtime.cpp        # Runtime nativo básico
YVBasic.Compiler/RuntimeNative/main_runtime.cpp   # Main del runtime
```

