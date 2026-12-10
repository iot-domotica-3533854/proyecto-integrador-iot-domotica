# Integración: servidor, MQTT y Home Assistant

> Referencia común para que los cinco nodos de cada equipo se integren en su Raspberry Pi 3 con el mismo contrato de comunicación.

| Carpeta | Propósito |
|---|---|
| [`mqtt/`](mqtt/) | Contrato de tópicos y cargas útiles (obligatorio para todos los nodos) y diagnóstico con `mosquitto_sub` |
| [`docker/`](docker/) | `docker-compose.yml` con Mosquitto y Home Assistant, configuración del broker e instalación en la Raspberry Pi |
| [`home-assistant/`](home-assistant/) | Configuración de ejemplo, paquetes MQTT por nodo y automatizaciones de referencia |
| [`camaras/`](camaras/) | Integración de la cámara IP del Nodo 5 y criterios de privacidad |
| [`procedimiento/`](procedimiento/) | Procedimiento de integración de nodos en 11 pasos |
| [`pruebas-aceptacion/`](pruebas-aceptacion/) | Matriz extremo a extremo y acta de aceptación A1–A6 |

## Arquitectura

```
[Nodos ESP32/Wemos] --Wi-Fi/MQTT--> [Mosquitto :1883] <--> [Home Assistant :8123] --> panel, automatizaciones, avisos
                                         Raspberry Pi 3 (Docker)          ^
[Cámara IP] --RTSP/ONVIF (LAN)-------------------------------------------|
```

## Reglas

1. Ningún nodo publica fuera del contrato de [`mqtt/contrato-topicos.md`](mqtt/contrato-topicos.md). Un cambio al contrato se propone por PR con revisión del instructor.
2. Los archivos de esta carpeta son plantillas comunes. Cada equipo guarda sus adaptaciones en `equipos/equipo-XX/servidor/`.
3. Credenciales solo en archivos ignorados por Git (`.env`, `secrets.yaml`, `passwd`, `secrets.h`).
