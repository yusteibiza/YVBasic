## Reglas obligatorias de ejecución y pruebas

- Nunca ejecutar pruebas sin un timeout.
- Timeout máximo de ejecución de programas de prueba: 30 segundos.
- Timeout máximo de compilación: 180 segundos.
- Si un proceso supera el timeout, detenerlo e investigar.
- Nunca repetir una prueba bloqueada sin corregir su causa.
- Nunca dejar procesos bloqueados en segundo plano.
- No considerar una prueba correcta hasta que el proceso finalice.
- No avanzar a otra fase si existen errores críticos pendientes.
- Comprobar que todos los bucles del Parser consumen tokens.
- Añadir pruebas de regresión para cada bloqueo corregido.
- Está terminantemente prohibido declarar una funcionalidad como implementada,
compilada o funcional sin evidencias verificables obtenidas mediante pruebas reales.
Si no se puede comprobar, debe marcarse explícitamente como no verificada.

## Arquitectura y organización

- IDE: C#, `net11.0-windows`, WinForms, `WinExe`; no aplicar Native AOT. Compilador: C# .NET 11 con backend LLVM. Runtime: C++. Los PE Windows x86 y x64 emitidos a partir de VB6 no deben depender de .NET ni del CLR. No cambiar estas decisiones sin autorización.
- Mantener en la raíz únicamente la solución, la configuración global y la documentación principal. Ubicar fuentes en `src/`, pruebas en `tests/`, muestras VB6 en `samples/`, documentación en `docs/` y publicaciones en `dist/`. Usar `.tmp/` o el directorio temporal del sistema para experimentos; no guardar artefactos generados junto al código.
- Usar los cuatro scripts de `scripts/`; corregirlos en su ubicación, sin crear variantes ni pedir entrada interactiva. Las rutas pueden contener espacios.
- Trabajar en tareas pequeñas. Revisar dependencias e historial antes de borrar, mover o consolidar código; preservar cambios ajenos, reutilizar la lógica existente y evitar tocar componentes no relacionados.
- No crear stubs que devuelvan éxito simulado, ni fabricar o copiar binarios como salida del producto. Verificar códigos de salida con procesos terminados, ventana del IDE y, para los PE del compilador, arquitectura, importaciones y resultados de ejecución.
- Después de cada modificación, compilar y ejecutar las pruebas pertinentes; registrar regresiones y limitaciones en `docs/STATUS.md`.
