# Pruebas · Nodo 3 · Control de cargas y medición de corriente

Propósito: demostrar con resultados verificables que el nodo cumple sus criterios de aceptación, incluido el comportamiento ante fallos.

- [`matriz-pruebas.md`](matriz-pruebas.md): casos precargados derivados de la guía. Añada casos propios con ID consecutivo.
- `resultados/`: registros en bruto (logs de serie, logs de `mosquitto_sub`, tablas CSV de mediciones).

Reglas:

1. Acuerde umbrales, tiempos de espera y condiciones antes de ejecutar.
2. Registre resultado esperado y obtenido; no ajuste el esperado después de observar.
3. Si una prueba falla, abra un Issue «Incidencia», corrija y repita; anote la fecha de repetición.
4. Formato completo de cada caso: [`plantillas/plantilla-prueba.md`](../../../plantillas/plantilla-prueba.md).
