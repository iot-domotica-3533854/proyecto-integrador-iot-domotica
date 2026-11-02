# Arquitectura común de referencia

## Vista general

```mermaid
flowchart TB
  subgraph Campo[Nodos de campo · ESP32]
    direction LR
    N1[Nodo 1 Ambiental<br/>DHT11 + TSL2591]
    N2[Nodo 2 Acceso<br/>RC522 + salida BT]
    N3[Nodo 3 Cargas<br/>Relé + SCT013]
    N4[Nodo 4 Riego<br/>Higrómetro + YF-S401 + EV 12 V]
    N5[Nodo 5 Seguridad<br/>PIR + sirena 12 V]
  end
  subgraph Servidor[Raspberry Pi 3 · Raspberry Pi OS 64 bits · Docker]
    MQ[(Mosquitto<br/>1883/tcp)]
    HA[Home Assistant<br/>8123/tcp]
  end
  CAM[Cámara IP<br/>RTSP/ONVIF]
  RT[Router del laboratorio<br/>DHCP con reservas]
  CEL[Celular / PC en la LAN]
  Campo -- Wi-Fi 2,4 GHz · MQTT --> MQ
  MQ <--> HA
  CAM -- vídeo --> HA
  HA -- interfaz web --> CEL
  RT --- Servidor
  RT --- CAM
```

## Capas y responsabilidades

| Capa | Elemento | Responsabilidad | Documentación |
|---|---|---|---|
| Percepción y actuación | Sensores, actuadores, etapas de potencia | Medir y accionar con seguridad eléctrica | `nodos/*/hardware/` |
| Control local | ESP32 (firmware) | Validar datos, mantener estados seguros, operar aunque falle la red | `nodos/*/firmware/` |
| Comunicación | Wi-Fi + MQTT | Telemetría, estados, órdenes, eventos y disponibilidad | `integracion/mqtt/contrato-topicos.md` |
| Intermediación | Mosquitto (contenedor) | Recibir y distribuir mensajes; autenticación | `integracion/docker/` |
| Integración y presentación | Home Assistant (contenedor) | Entidades, panel, automatizaciones, historial, cámara | `integracion/home-assistant/` |
| Vídeo | Cámara IP | Flujo de vídeo por su protocolo nativo (no por MQTT) | `integracion/camaras/` |

## Tarjetas disponibles

ESP32-S2, ESP32 DOIT DevKit V1 y Wemos D1. Elija según GPIO, ADC, buses, alimentación y bibliotecas; no asuma compatibilidad eléctrica o de pines entre placas. Registre la decisión en el README del nodo (sección 3, Diseño).

Puntos de atención al elegir:

- Niveles lógicos de 3,3 V: verifique si el módulo trabaja a 5 V y si requiere adaptación.
- ADC: rango de entrada, atenuación configurada, no linealidad y pines del ADC que se ven afectados por el uso de Wi-Fi (consulte la documentación de Espressif para la tarjeta exacta).
- Pines de arranque (strapping) y pines reservados para la memoria flash: evítelos para entradas o salidas críticas.
- Wemos D1 (ESP8266) tiene un único ADC y menos GPIO; la biblioteca Wi-Fi es distinta (`ESP8266WiFi.h`).

## Servidor por equipo

- Raspberry Pi 3 con Raspberry Pi OS Lite de 64 bits. Home Assistant dejó de publicar imágenes para arquitecturas de 32 bits (armv7) a partir de la versión 2025.12, por lo que una instalación de 32 bits no recibirá actualizaciones; la Raspberry Pi 3 sí admite el sistema de 64 bits ([Home Assistant, 2025](https://www.home-assistant.io/blog/2025/05/22/deprecating-core-and-supervised-installation-methods-and-32-bit-systems/)).
- Docker y Docker Compose ejecutan Mosquitto y Home Assistant (método «Home Assistant Container»).
- Acceso desde celular por la red local: `http://<ip-raspberry>:8123`.
- Se recomienda reservar IP por MAC en el router para la Raspberry Pi y la cámara.
- La Raspberry Pi 3 tiene 1 GB de RAM: evite instalar servicios adicionales no necesarios y use una tarjeta microSD de buena calidad (clase A1 o superior) con respaldo periódico.

Procedimiento de instalación: [`integracion/docker/instalacion-raspberry.md`](../integracion/docker/instalacion-raspberry.md).

## Reglas comunes de comunicación

- Mosquitto es el broker. Antes de programar, el equipo acuerda la convención de tópicos y el formato de mensajes (ver contrato).
- Distinguir telemetría, estado, órdenes y eventos; documentar unidad, tipo de dato, frecuencia, significado y ejemplo de cada mensaje.
- Definir disponibilidad (mensaje de última voluntad, LWT) y cómo se detecta un dato obsoleto. Una última lectura retenida no garantiza que el sensor siga conectado.
- Las órdenes se confirman mediante un estado o resultado observable.
- La cámara se integra por el protocolo que soporte; MQTT no transporta imágenes.
- No almacenar contraseñas, tokens ni claves Wi-Fi en el repositorio. Incluir archivos de ejemplo sin secretos.

## Secuencia técnica recomendada

1. Validar por separado la alimentación, el cableado y la lectura o accionamiento de cada componente.
2. Construir el nodo mínimo y comprobar su comportamiento local antes de añadir red.
3. Conectar el nodo a MQTT y verificar los mensajes con una herramienta de diagnóstico.
4. Configurar entidades y visualización en Home Assistant.
5. Integrar los cinco nodos, la cámara y las automatizaciones contextualizadas.
6. Probar condiciones anómalas, pérdida de conectividad y recuperación; documentar resultados y límites.
