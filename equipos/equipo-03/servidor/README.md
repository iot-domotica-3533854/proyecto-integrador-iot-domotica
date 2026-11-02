# Servidor del equipo 03 (Raspberry Pi 3)

Configuración propia del equipo, derivada de la referencia común en [`integracion/`](../../../integracion/). Nunca incluya secretos.

## Qué guardar aquí

| Archivo | Contenido |
|---|---|
| `instalacion.md` | Pasos reales seguidos, versiones (SO, Docker, imágenes) y diferencias con la guía común |
| `docker-compose.override.yml` | Solo si cambia algo respecto a `integracion/docker/docker-compose.yml` |
| `home-assistant/packages/` | Paquetes adaptados al entorno (copias editadas de los paquetes comunes) |
| `home-assistant/automatizaciones.yaml` | Automatizaciones del entorno |
| `mapa-topicos.md` | Tópicos efectivos del equipo (con su `<entorno>`) |
| `entidades.md` | Lista de entidades de los cinco nodos |
| `respaldos.md` | Cómo y cuándo se respalda la configuración (sin credenciales) |

## Datos del servidor (sin secretos)

| Dato | Valor |
|---|---|
| Sistema operativo | Raspberry Pi OS Lite 64 bits, versión: |
| Docker / Compose | versión: |
| Imagen Home Assistant | etiqueta: |
| Imagen Mosquitto | etiqueta: |
| Hostname | `rpi-eq03` |
| Reserva DHCP | Sí / No |
