# Matriz de pruebas · Nodo 3 · Control de cargas y medición de corriente

Versión de firmware probada: `n03-v?.?` / commit `_______` · Tarjeta: ____ · Entorno: ____

| ID | Requisito / caso | Precondición | Procedimiento | Resultado esperado | Resultado obtenido | Pasa | Evidencia | Acción correctiva | Responsable | Fecha |
|---|---|---|---|---|---|---|---|---|---|---|
| P01 | Conmutación local del relé | Sin carga peligrosa | Activar/desactivar cada canal 10 veces | Estado físico coincide con el estado publicado |  | [ ] |  |  |  |  |
| P02 | Estado seguro al reiniciar | Canal 1 activo | Reiniciar el ESP32 | Arranca con ambos canales desactivados y publica OFF |  | [ ] |  |  |  |  |
| P03 | Lectura en reposo | SCT013 sin conductor o sin carga | Registrar 20 lecturas | Valor cercano a cero; ruido documentado |  | [ ] |  |  |  |  |
| P04 | Lectura con carga conocida | Carga de prueba aprobada | Registrar lecturas y comparar con instrumento de referencia | Desviación calculada y documentada |  | [ ] |  |  |  |  |
| P05 | Orden desde Home Assistant | Paquete `nodo_cargas.yaml` cargado | Accionar el interruptor en el panel | Relé cambia y la entidad refleja el estado confirmado |  | [ ] |  |  |  |  |
| P06 | Desconexión MQTT | Canal activo | Detener Mosquitto 60 s | El relé mantiene el estado definido en el diseño; reconexión publica estado real |  | [ ] |  |  |  |  |
| P07 | Unidades en interfaz | Panel abierto | Revisar entidades | Corriente en A (RMS); no se muestra potencia ni energía |  | [ ] |  |  |  |  |
| P08 | Recuperación tras reinicio del servidor | Nodo integrado | Reiniciar la Raspberry Pi | El nodo reconecta y publica `online` y estados |  | [ ] |  |  |  |  |
| P09 | Disponibilidad (LWT) | Nodo conectado | Desenergizar el nodo | El broker publica `offline`; HA muestra no disponible |  | [ ] |  |  |  |  |

Resumen: __ de __ pruebas aprobadas · Defectos abiertos: # · Fecha de cierre: ____
