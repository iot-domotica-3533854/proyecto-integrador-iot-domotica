# Política de seguridad

Este proyecto es un prototipo educativo. No es un sistema certificado de seguridad, control de acceso, alarma ni uso clínico.

## Información que nunca debe subirse

- Contraseñas y SSID reales de Wi-Fi.
- Usuarios y contraseñas del broker MQTT (`passwd`, `mosquitto_passwd`).
- Usuario, contraseña, URL RTSP con credenciales o token de la cámara IP.
- `secrets.yaml` de Home Assistant, tokens de acceso de larga duración, `.storage/`.
- `secrets.h`, `.env` o cualquier archivo con credenciales reales.
- Datos personales: nombres asociados a UID de tags RFID, imágenes de personas sin consentimiento.

El archivo `.gitignore` bloquea los nombres de archivo más comunes y la verificación automática (`.github/workflows/verificacion.yml`) rechaza PR con secretos evidentes o archivos pesados. Estas medidas no sustituyen la revisión humana.

## Si se publica un secreto por error

1. Avise inmediatamente al instructor mediante un Issue con la etiqueta `seguridad` (sin copiar el secreto).
2. Cambie de inmediato la contraseña o revoque el token afectado. Borrar el archivo no basta: el valor queda en el historial de Git.
3. El instructor decidirá si es necesario reescribir el historial (por ejemplo con `git filter-repo`) y lo coordinará con todos los equipos.

## Buenas prácticas de red

- Trabajar en una red local controlada del laboratorio.
- No abrir puertos del router hacia Internet ni exponer Home Assistant, Mosquitto o la cámara.
- Usar credenciales únicas por equipo y por servicio; deshabilitar el acceso anónimo en Mosquitto.
- Reservar IP por MAC para la Raspberry Pi y la cámara cuando el router lo permita.

## Seguridad eléctrica

Ver [`docs/03_normas_de_seguridad.md`](docs/03_normas_de_seguridad.md). Toda prueba con tensión de red requiere autorización, supervisión del instructor y montaje protegido.
