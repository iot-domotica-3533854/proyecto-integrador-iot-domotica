# Matriz de pruebas · Nodo 2 · Control de acceso RFID

Versión de firmware probada: `n02-v?.?` / commit `_______` · Tarjeta: ____ · Entorno: ____

| ID | Requisito / caso | Precondición | Procedimiento | Resultado esperado | Resultado obtenido | Pasa | Evidencia | Acción correctiva | Responsable | Fecha |
|---|---|---|---|---|---|---|---|---|---|---|
| P01 | Lectura consistente de tags | Nodo en reposo | Presentar cada tag 10 veces | 10/10 lecturas correctas por tag |  | [ ] |  |  |  |  |
| P02 | Tag autorizado | Tag A en lista | Presentar tag A | Salida activa durante T s y vuelve a inactiva; evento `autorizado` |  | [ ] |  |  |  |  |
| P03 | Tag no autorizado / desconocido | Tag C fuera de lista | Presentar tag C | Salida no se activa; evento `denegado` |  | [ ] |  |  |  |  |
| P04 | Lectura repetida | Salida activa | Presentar tag A repetidamente | No se reinicia ni prolonga indebidamente la apertura |  | [ ] |  |  |  |  |
| P05 | Lector desconectado | Nodo en marcha | Desconectar el RC522 | Evento de fallo; salida permanece inactiva |  | [ ] |  |  |  |  |
| P06 | Pérdida de red | Nodo conectado | Apagar el punto de acceso y presentar tags | Comportamiento local documentado; nunca apertura no autorizada |  | [ ] |  |  |  |  |
| P07 | Reinicio | Salida activa | Reiniciar el ESP32 | Arranca con salida inactiva (estado seguro) |  | [ ] |  |  |  |  |
| P08 | Registro en Home Assistant | Paquete `nodo_acceso.yaml` cargado | Realizar P02 y P03 | Historial con eventos autorizado y denegado |  | [ ] |  |  |  |  |
| P09 | Recuperación tras reinicio del servidor | Nodo integrado | Reiniciar la Raspberry Pi | El nodo reconecta y publica `online` y estados |  | [ ] |  |  |  |  |
| P10 | Disponibilidad (LWT) | Nodo conectado | Desenergizar el nodo | El broker publica `offline`; HA muestra no disponible |  | [ ] |  |  |  |  |

Resumen: __ de __ pruebas aprobadas · Defectos abiertos: # · Fecha de cierre: ____
