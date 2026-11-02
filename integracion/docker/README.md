# Servidor con Docker (Raspberry Pi 3)

Despliegue de referencia: Mosquitto (broker MQTT) y Home Assistant Container con Docker Compose.

| Archivo | Uso |
|---|---|
| [`instalacion-raspberry.md`](instalacion-raspberry.md) | Procedimiento paso a paso desde la microSD vacía |
| [`docker-compose.yml`](docker-compose.yml) | Servicios `mosquitto` y `homeassistant` |
| [`.env.example`](.env.example) | Variables (zona horaria). Copiar a `.env` |
| [`mosquitto/config/mosquitto.conf`](mosquitto/config/mosquitto.conf) | Broker con autenticación y persistencia |

Requisito: sistema operativo de 64 bits. Home Assistant dejó de dar soporte a sistemas de 32 bits (anuncio oficial: <https://www.home-assistant.io/blog/2025/05/22/deprecating-core-and-supervised-installation-methods-and-32-bit-systems/>).

## Uso rápido

```bash
cp .env.example .env
docker compose up -d
docker compose ps
docker compose logs -f mosquitto
```
