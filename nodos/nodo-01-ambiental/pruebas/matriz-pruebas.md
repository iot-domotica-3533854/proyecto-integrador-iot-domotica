# Matriz de pruebas · Nodo 1 · Medición de variables ambientales

Versión de firmware probada: `n01-v?.?` / commit `_______` · Tarjeta: ____ · Entorno: ____

| ID | Requisito / caso | Precondición | Procedimiento | Resultado esperado | Resultado obtenido | Pasa | Evidencia | Acción correctiva | Responsable | Fecha |
|---|---|---|---|---|---|---|---|---|---|---|
| P01 | Lectura normal de temperatura y humedad | Nodo energizado 2 min | Observar 10 lecturas consecutivas en monitor serie | Valores plausibles con unidad, intervalo constante |  | [ ] |  |  |  |  |
| P02 | Respuesta del TSL2591 a la luz | Iluminación ambiente estable | Cubrir el sensor y luego iluminarlo con una linterna | La iluminancia baja y sube de forma coherente |  | [ ] |  |  |  |  |
| P03 | Dos condiciones ambientales | Condición A (ambiente) y B (cerca de fuente de calor controlada o zona sombreada) | Registrar 5 lecturas en cada condición | Diferencia observable y registrada |  | [ ] |  |  |  |  |
| P04 | Sensor DHT11 desconectado | Nodo en marcha | Desconectar la línea de datos del DHT11 | Se publica evento de error, el nodo no se bloquea, la luz sigue publicándose |  | [ ] |  |  |  |  |
| P05 | Publicación MQTT | Broker activo | Suscribirse a `<entorno>/ambiental/#` | Llegan los tres tópicos con formato del contrato |  | [ ] |  |  |  |  |
| P06 | Pérdida de Wi-Fi y recuperación | Nodo publicando | Apagar el punto de acceso 60 s y restablecer | Disponibilidad `offline`, luego reconexión y `online` sin reiniciar el nodo |  | [ ] |  |  |  |  |
| P07 | Entidades en Home Assistant | Paquete `nodo_ambiental.yaml` cargado | Abrir el panel | Tres entidades con unidad; pasan a no disponible si el nodo se apaga |  | [ ] |  |  |  |  |
| P08 | Recuperación tras reinicio del servidor | Nodo integrado | Reiniciar la Raspberry Pi | El nodo reconecta y publica `online` y estados |  | [ ] |  |  |  |  |
| P09 | Disponibilidad (LWT) | Nodo conectado | Desenergizar el nodo | El broker publica `offline`; HA muestra no disponible |  | [ ] |  |  |  |  |

Resumen: __ de __ pruebas aprobadas · Defectos abiertos: # · Fecha de cierre: ____
