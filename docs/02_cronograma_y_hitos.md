# Cronograma y hitos

**Periodo de ejecución:** 3 de noviembre al 14 de diciembre de 2026 (seis semanas).
Las fechas de cierre H1–H6 son objetivos de revisión al final de cada semana.
Si la programación presencial del grupo establece otro día de revisión, el
instructor debe actualizar esta tabla antes de publicar el repositorio.

Plan de referencia: dos sesiones prácticas de tres horas por semana, más los
bloques de transferencia que programe el instructor. Si el tiempo cambia, se
prioriza la versión mínima funcional y se dejan las extensiones como opcionales;
no se eliminan las pruebas de seguridad ni la evidencia de aprendizaje.

## Plan semanal

| Semana | Periodo | Fase | Nodo especialista (equipo autor) | Resto de equipos | Hito |
|---|---|---|---|---|---|
| 1 | 03–09 nov. | 1. Inicio y especialización | Investigación y diseño del nodo asignado | Ficha de entorno, inventario, preparación de estaciones | H1 · 10 nov. |
| 2 | 10–16 nov. | 2. Nodo especialista | Montaje y validación local; preparación de la demostración | Estudio de las guías; validación de componentes por separado | H2 · 17 nov. |
| 3 | 17–23 nov. | 3. Transferencia y replicación | Presentación de transferencia (30 min); apoyo a receptores | Reproducción de la prueba clave; réplica de los nodos | H3 · 24 nov. |
| 4 | 24–30 nov. | 4. Servidor e integración | MQTT y Home Assistant del nodo | Raspberry Pi, Docker, Mosquitto, Home Assistant; integración de los cinco nodos y cámara | H4 · 1 dic. |
| 5 | 01–09 dic. | 5. Contextualización y pruebas | Panel y automatizaciones del nodo | Panel por entorno; pruebas de anomalía, desconexión y recuperación | H5 · 10 dic. |
| 6 | 10–16 dic. | 6. Validación y entrega | Pruebas de aceptación, respaldo y manual | Demostración integrada, presentación, banco de preguntas, evaluación individual | H6 · 15 dic. |

## Fechas y responsables de revisión

| Hito | Fecha objetivo | Responsable de revisión |
|---|---|---|
| H1 | 2026-11-10 | Instructor |
| H2 | 2026-11-17 | Instructor |
| H3 | 2026-11-24 | Instructor + equipo receptor |
| H4 | 2026-12-01 | Instructor |
| H5 | 2026-12-10 | Instructor + equipo par |
| H6 | 2026-12-15 | Instructor |

## Cómo se refleja en GitHub

- Cada hito es un milestone (`H1 · Fase 1: Inicio y especialización`, …). Lo crea `scripts/configurar_github.sh`.
- Toda tarea o incidencia se asocia al milestone de su fase; el porcentaje de avance de GitHub muestra los Issues cerrados.
- Para solicitar la aprobación, el equipo abre un Issue «Entrega de hito» con las rutas de evidencia.
- Al aprobar, el instructor cierra el Issue y crea una etiqueta de versión (tag) que congela el estado aprobado:

```bash
git switch main && git pull
git tag -a eq01-H2 -m "Equipo 01 · H2 aprobado: nodo ambiental validado localmente"
git push origin eq01-H2
```

## Correspondencia entre hitos del nodo y fases del proyecto

| Hito del nodo | Semana | Fase del proyecto |
|---|---|---|
| 1. Comprender y diseñar | 1 | Fase 1 (H1) |
| 2. Validar localmente | 2 | Fase 2 (H2) |
| 3. Comunicar (MQTT) | 3–4 | Fases 3–4 (H3–H4) |
| 4. Integrar y contextualizar | 4–5 | Fases 4–5 (H4–H5) |
| 5. Verificar y transferir | 3 y 5–6 | Fase 3 (transferencia inicial) y fases 5–6 (H5–H6) |

## Sesión de tres horas

| Actividad | Tiempo | Producto |
|---|---|---|
| Revisar meta, bitácora, riesgos e Issues abiertos | 15 min | Objetivo de sesión y riesgos actualizados |
| Consultar documentación y concretar diseño o prueba | 30 min | Decisión técnica respaldada por fuente o hipótesis |
| Montar, cablear, programar o integrar con cambios controlados | 75 min | Versión de montaje/código identificada (commit) |
| Ejecutar pruebas, medir y registrar evidencias | 30 min | Resultados, fotografías, capturas o logs |
| Corregir defectos y repetir pruebas relevantes | 20 min | Corrección verificada o pendiente documentado |
| Actualizar bitácora, hacer push y asignar siguiente paso | 10 min | Rama actualizada y tareas con responsable |

Cada sesión cierra con evidencia verificable, un estado claro (aprobado /
pendiente / bloqueado) y un siguiente paso.
