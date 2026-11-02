# Glosario

| Término | Definición en el contexto del proyecto |
|---|---|
| ADC | Conversor analógico-digital del microcontrolador. Tiene rango, resolución y no linealidad propios de cada tarjeta. |
| Acondicionamiento de señal | Circuito que adapta una señal (por ejemplo, la del SCT013) al rango seguro del ADC. |
| Broker | Servidor MQTT que recibe y distribuye mensajes; en el proyecto, Mosquitto. |
| Branch (rama) | Línea de trabajo independiente en Git. Cada cambio significativo se hace en su rama. |
| Commit | Registro de un conjunto de cambios con mensaje descriptivo y autor. |
| Contenedor | Proceso aislado con sus dependencias, gestionado por Docker. |
| Diodo de rueda libre | Diodo en paralelo con una carga inductiva de corriente continua que limita el pico de tensión al desconectarla. |
| Disponibilidad | Indicación de si un nodo está conectado (`online`/`offline`), normalmente con LWT retenido. |
| Entidad | Representación de un sensor, interruptor o evento dentro de Home Assistant. |
| Evidencia | Registro verificable (foto, captura, log, tabla de resultados, vídeo) de que algo se hizo y funcionó. |
| Histéresis | Diferencia entre umbral de activación y de desactivación para evitar conmutaciones frecuentes. |
| Hito (milestone) | Punto de control de fase (H1–H6) con evidencias de aprobación. |
| Issue | Registro en GitHub de una tarea, incidencia, entrega o transferencia. |
| LWT (Last Will and Testament) | Mensaje que el broker publica si el cliente se desconecta de forma inesperada. |
| Payload | Contenido de un mensaje MQTT (texto o JSON). |
| PIR | Sensor infrarrojo pasivo de movimiento (HC-SR501). |
| Pull Request (PR) | Solicitud para integrar una rama en `main`, con revisión y verificación automática. |
| QoS | Nivel de calidad de servicio MQTT (0, 1, 2). |
| Retain | Indicador MQTT para que el broker conserve el último mensaje de un tópico. |
| RMS | Valor eficaz de una magnitud alterna; el nodo 3 mide corriente RMS, no potencia ni energía. |
| RTSP / ONVIF | Protocolos usados por cámaras IP para vídeo y descubrimiento/control. |
| SPI / I2C | Buses de comunicación serie entre el microcontrolador y periféricos (RC522 usa SPI; TSL2591 usa I2C). |
| Tag (Git) | Etiqueta que marca una versión concreta, por ejemplo `eq01-H2`. |
| Tópico | Dirección jerárquica de un mensaje MQTT, p. ej. `vivienda/ambiental/tele/temperatura`. |
| UID | Identificador de un tag RFID; no es una credencial criptográfica. |
