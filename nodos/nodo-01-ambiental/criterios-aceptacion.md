# Criterios de aceptación · Nodo 1 · Medición de variables ambientales

Marque cada criterio solo cuando exista evidencia en el repositorio. Indique la ruta. El instructor valida en la columna final.

## Criterios técnicos del nodo

| # | Criterio | Cumple | Evidencia (ruta) | Validó |
|---|---|---|---|---|
| 1 | Lectura coherente de temperatura, humedad e iluminación en al menos dos condiciones reproducibles. | [ ] |  |  |
| 2 | Unidades identificadas en serie, MQTT y Home Assistant (°C, %, lx). | [ ] |  |  |
| 3 | Publicación MQTT verificable con el formato del contrato y número de secuencia. | [ ] |  |  |
| 4 | Lectura inválida o sensor desconectado detectados sin bloquear el nodo. | [ ] |  |  |
| 5 | Disponibilidad (LWT) operativa y recuperación tras pérdida de Wi-Fi o broker. | [ ] |  |  |
| 6 | Entidades y panel en Home Assistant coherentes con el entorno. | [ ] |  |  |

## Criterios comunes

| # | Criterio | Cumple | Evidencia (ruta) | Validó |
|---|---|---|---|---|
| C1 | La función principal se demuestra en condiciones normales y con al menos una condición de fallo. | [ ] |  |  |
| C2 | Unidades, límites, versiones y resultados observados registrados; no se inventan valores de calibración ni especificaciones. | [ ] |  |  |
| C3 | La integración distingue órdenes, estados reportados y disponibilidad; se comprueba qué ocurre si se pierde MQTT. | [ ] |  |  |
| C4 | Un integrante explica una decisión técnica y ejecuta una prueba sin depender de otro compañero. | [ ] |  |  |
| C5 | Firmware y configuración versionados sin secretos; tag de versión aprobado. | [ ] |  |  |
| C6 | Otro equipo reprodujo la prueba clave con la documentación (acta validada). | [ ] |  |  |

Decisión final: [ ] Aprobado · [ ] Aprobado con limitaciones declaradas · [ ] No aprobado — Fecha: ____ — Instructor: ____
