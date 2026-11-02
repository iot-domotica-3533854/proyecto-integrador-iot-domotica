# Cámara IP (Nodo 5)

> Criterios para integrar la cámara IP en Home Assistant sin exponer credenciales ni vulnerar la privacidad.

## Procedimiento

1. Configure la cámara con la aplicación del fabricante: cambie la clave por defecto y actualice el firmware si es posible.
2. Solicite reserva DHCP para su dirección MAC.
3. Verifique el flujo RTSP desde un equipo de la LAN (por ejemplo con VLC) y anote la ruta del flujo según el manual del fabricante.
4. En Home Assistant: Ajustes → Dispositivos y servicios → Añadir integración → **ONVIF** (si la cámara lo soporta) o **Generic Camera** con la URL RTSP.
5. Guarde la URL con credenciales solo en Home Assistant (`secrets.yaml` o la propia integración).
6. Añada la tarjeta de la cámara al panel junto al estado del Nodo 5.

## Reglas

- El video no viaja por MQTT; por MQTT solo se publican eventos y estados del nodo.
- No exponga la cámara a Internet ni abra puertos en el router.
- Oriente la cámara solo a la zona de prueba; informe a las personas presentes y no publique imágenes con rostros identificables en el repositorio.
- En las evidencias, use capturas que oculten IP, usuario y clave.

## Evidencias (H4–H5)

- Captura del panel con la cámara y el estado de seguridad.
- Prueba: movimiento con sistema armado → evento → aviso en Home Assistant, con tiempos registrados.
