# Matriz de pruebas · Nodo 4 · Riego, humedad del suelo y caudal

Versión de firmware probada: `n04-v?.?` / commit `_______` · Tarjeta: ____ · Entorno: ____

| ID | Requisito / caso | Precondición | Procedimiento | Resultado esperado | Resultado obtenido | Pasa | Evidencia | Acción correctiva | Responsable | Fecha |
|---|---|---|---|---|---|---|---|---|---|---|
| P01 | Caracterización seco/húmedo | Sustrato seco y húmedo preparados | 5 lecturas por condición, 3 repeticiones | Rangos separados y repetibles; tabla de caracterización |  | [ ] |  |  |  |  |
| P02 | Accionamiento de la válvula | Fuente 12 V y etapa aprobadas | Abrir y cerrar 5 veces | Apertura/cierre audibles y estado publicado coherente |  | [ ] |  |  |  |  |
| P03 | Calibración de pulsos | Recipiente graduado | Riego hasta 0,5 L y 1 L | Factor de pulsos calculado y error documentado |  | [ ] |  |  |  |  |
| P04 | Riego automático con histéresis | Umbrales configurados | Secar y humedecer el sustrato | Inicia bajo umbral inferior y termina sobre superior sin oscilar |  | [ ] |  |  |  |  |
| P05 | Tiempo máximo | Umbral no alcanzable | Iniciar riego | Cierre al tiempo máximo; modo `fallo` o `pausa` según diseño |  | [ ] |  |  |  |  |
| P06 | Ausencia de flujo | Válvula abierta, suministro cortado | Iniciar riego | Detecta ausencia de pulsos y cierra |  | [ ] |  |  |  |  |
| P07 | Pérdida de MQTT durante riego | Riego activo | Detener Mosquitto | El nodo completa o corta el riego de forma segura localmente |  | [ ] |  |  |  |  |
| P08 | Recuperación tras reinicio del servidor | Nodo integrado | Reiniciar la Raspberry Pi | El nodo reconecta y publica `online` y estados |  | [ ] |  |  |  |  |
| P09 | Disponibilidad (LWT) | Nodo conectado | Desenergizar el nodo | El broker publica `offline`; HA muestra no disponible |  | [ ] |  |  |  |  |

Resumen: __ de __ pruebas aprobadas · Defectos abiertos: # · Fecha de cierre: ____
