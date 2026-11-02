# Matriz de pruebas · Nodo 5 · Seguridad, cámara IP y alarma

Versión de firmware probada: `n05-v?.?` / commit `_______` · Tarjeta: ____ · Entorno: ____

| ID | Requisito / caso | Precondición | Procedimiento | Resultado esperado | Resultado obtenido | Pasa | Evidencia | Acción correctiva | Responsable | Fecha |
|---|---|---|---|---|---|---|---|---|---|---|
| P01 | Estabilización y detección PIR | PIR recién energizado | Esperar estabilización y cruzar la zona | Detección tras el tiempo previsto; tiempo de retención medido |  | [ ] |  |  |  |  |
| P02 | Desarmado | Modo desarmado | Provocar movimiento | Evento registrado sin sirena |  | [ ] |  |  |  |  |
| P03 | Armado y alarma | Modo armado | Provocar movimiento | Modo `alarma`, sirena ON, se detiene a la duración máxima |  | [ ] |  |  |  |  |
| P04 | Falsas alarmas | Modo armado, zona sin personas | Observar 10 min con cambios de luz/corrientes de aire | Número de falsas alarmas registrado y analizado |  | [ ] |  |  |  |  |
| P05 | Cámara en Home Assistant | Integración configurada | Abrir el panel y reiniciar la cámara | Vídeo accesible y misma IP tras reinicio |  | [ ] |  |  |  |  |
| P06 | Pérdida del servidor | Modo armado | Detener Home Assistant/Mosquitto y provocar movimiento | Comportamiento local definido (p. ej., sirena local) y sincronización al volver |  | [ ] |  |  |  |  |
| P07 | Reporte de eventos | Varios eventos generados | Exportar historial | Fecha/hora, tipo de evento, modo y resultado |  | [ ] |  |  |  |  |
| P08 | Recuperación tras reinicio del servidor | Nodo integrado | Reiniciar la Raspberry Pi | El nodo reconecta y publica `online` y estados |  | [ ] |  |  |  |  |
| P09 | Disponibilidad (LWT) | Nodo conectado | Desenergizar el nodo | El broker publica `offline`; HA muestra no disponible |  | [ ] |  |  |  |  |

Resumen: __ de __ pruebas aprobadas · Defectos abiertos: # · Fecha de cierre: ____
