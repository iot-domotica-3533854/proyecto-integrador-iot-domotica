# Rúbrica de evaluación común

## Criterios y pesos

| Criterio | Peso | Evidencias principales | Ubicación típica |
|---|---|---|---|
| Diseño hardware, conexiones y seguridad | 20 % | Esquemas, tabla de pines, justificación de alimentación y protección, montaje seguro | `nodos/*/hardware/`, `equipos/*/replicas/` |
| Firmware y funcionamiento local | 20 % | Código versionado, lecturas/acciones, manejo de errores, pruebas unitarias | `nodos/*/firmware/`, `nodos/*/pruebas/` |
| Comunicación e integración | 20 % | MQTT, formato de mensajes, disponibilidad, entidades y panel de Home Assistant | `equipos/*/servidor/`, `fase-4-*` |
| Pruebas y diagnóstico | 20 % | Matriz de pruebas, mediciones, fallos, análisis de causa y recuperación | `fase-5-*`, Issues «Incidencia» |
| Documentación, contextualización y transferencia | 20 % | Manual reproducible, adaptación al entorno, evidencia de reproducción y socialización | `nodos/*/transferencia/`, `fase-6-*` |

## Niveles de desempeño

| Nivel | Descriptor |
|---|---|
| 4 — Sólido | Cumple el criterio de forma reproducible; justifica decisiones con documentación; registra pruebas y diagnostica fallos con autonomía. |
| 3 — Competente | Cumple la función y presenta evidencias suficientes; requiere apoyo menor o deja limitaciones claramente documentadas. |
| 2 — En desarrollo | Cumple parcialmente; las pruebas son incompletas o la documentación no permite repetir de forma consistente. |
| 1 — Inicial | No demuestra la función, carece de evidencia verificable o presenta riesgos técnicos no resueltos. |

## Descriptores por criterio

| Criterio | Nivel 1 | Nivel 3 | Nivel 4 |
|---|---|---|---|
| Diseño, conexiones y seguridad | Diseño incompleto o riesgo sin resolver | Cumple y justifica conexiones | Además anticipa riesgos y mejora el diseño |
| Firmware y función local | Función parcial o no reproducible | Funciona y aporta pruebas | Además diagnostica casos no previstos |
| Comunicación e integración | Mensajes/entidades ausentes o inconsistentes | MQTT y panel operativos | Además recuperación y estados bien diferenciados |
| Pruebas y diagnóstico | Sin procedimiento o resultados verificables | Matriz ejecutada y fallos documentados | Además explica causa y corrección |
| Documentación, contexto y transferencia | Manual incompleto, escasa participación | Manual reproducible y adaptación contextual | Además otro equipo replica y cada integrante defiende decisiones |

## Evidencia individual obligatoria

Además de la calificación grupal, cada participante debe:

1. Explicar un flujo completo desde el sensor o actuador hasta MQTT y Home Assistant.
2. Justificar una decisión de hardware o software con una fuente técnica.
3. Interpretar un resultado de prueba y proponer un diagnóstico.
4. Describir una medida de seguridad pertinente.

El registro se hace en [`evaluacion/evidencias-individuales.md`](../evaluacion/evidencias-individuales.md). En GitHub, la contribución individual también se observa en los commits, revisiones de PR e Issues asignados, por lo que cada integrante debe trabajar con su propia cuenta.
