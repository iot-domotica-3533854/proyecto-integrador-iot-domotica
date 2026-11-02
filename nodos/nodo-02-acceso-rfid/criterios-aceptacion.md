# Criterios de aceptación · Nodo 2 · Control de acceso RFID

Marque cada criterio solo cuando exista evidencia en el repositorio. Indique la ruta. El instructor valida en la columna final.

## Criterios técnicos del nodo

| # | Criterio | Cumple | Evidencia (ruta) | Validó |
|---|---|---|---|---|
| 1 | Lectura de las dos tarjetas autorizadas de prueba de forma consistente. | [ ] |  |  |
| 2 | Rechazo de una tarjeta no autorizada sin activar la salida. | [ ] |  |  |
| 3 | Registro del evento (autorizado/denegado) en MQTT y en el historial de Home Assistant. | [ ] |  |  |
| 4 | Estado de salida diferenciado de la confirmación física de puerta. | [ ] |  |  |
| 5 | Estado seguro al reiniciar y ante pérdida de red (sin apertura no autorizada). | [ ] |  |  |
| 6 | Salida exclusivamente de baja tensión; sin datos personales en el repositorio. | [ ] |  |  |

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
