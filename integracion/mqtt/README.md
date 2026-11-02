# MQTT

Contrato común de comunicación entre nodos y servidor: [`contrato-topicos.md`](contrato-topicos.md).

## Diagnóstico rápido (desde la Raspberry Pi)

```bash
# Ver todo el tráfico del entorno (ejemplo: vivienda)
docker exec -it mosquitto mosquitto_sub -h localhost -u USUARIO -P 'CLAVE' -t 'vivienda/#' -v

# Ver solo disponibilidad de los nodos
docker exec -it mosquitto mosquitto_sub -h localhost -u USUARIO -P 'CLAVE' -t '+/+/disponibilidad' -v

# Enviar una orden de prueba (Nodo 3, canal 1)
docker exec -it mosquitto mosquitto_pub -h localhost -u USUARIO -P 'CLAVE' -t 'vivienda/cargas/cmd/canal1' -m 'ON'
```

No pegue capturas con la clave visible. Para la evidencia, guarde el log de `mosquitto_sub` como `.txt`.

## Fallos frecuentes

| Síntoma | Causa probable | Verificación |
|---|---|---|
| El nodo no conecta (rc=5) | Usuario/clave incorrectos | Revisar `secrets.h` y `passwd` del broker |
| El nodo no conecta (rc=-2) | IP del broker o red Wi-Fi incorrecta | Hacer ping a la Raspberry Pi; la ESP32 solo usa 2,4 GHz |
| Entidad «no disponible» en HA | Tópico de disponibilidad distinto o nodo apagado | `mosquitto_sub -t '+/+/disponibilidad' -v` |
| Valores sin actualizar | Error de `value_template` o JSON mal formado | Ver el payload real con `mosquitto_sub` |
