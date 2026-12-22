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