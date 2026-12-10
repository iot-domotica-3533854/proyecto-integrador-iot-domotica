# Procedimiento de integración de los nodos y la cámara en Home Assistant

Base: carpeta `integracion/` del repositorio `proyecto-integrador-iot-domotica` (docker, mqtt, home-assistant, camaras).
Punto de partida: nodos publicando por MQTT y atendidos por Mosquitto en la Raspberry Pi; cámara probada con VLC por RTSP.

**Convención usada:** `<IP_RPI>` es la IP de la Raspberry Pi, `<ENTORNO>` es el segmento inicial de los tópicos (`vivienda`, `restaurante`, `tienda`, `hospital` o `laboratorio`), y `mqtt_user` es el usuario del broker.

---

## Paso 0. Verificar el servidor antes de tocar Home Assistant

**Acción** (en la Raspberry Pi, carpeta `~/servidor`):

```bash
docker compose ps
docker compose logs --tail 20 mosquitto
```

**Verificación**
- `mosquitto` y `homeassistant` aparecen en estado `running` (o `Up`).
- El log de Mosquitto no muestra errores de `passwd` ni de puerto.
- Interfaz accesible en `http://<IP_RPI>:8123`.

**Si falla:** `docker compose up -d`; si `passwd` no existe, créalo con `docker exec -it mosquitto mosquitto_passwd -c /mosquitto/config/passwd nodos` y reinicia el contenedor.

---

## Paso 1. Confirmar que cada nodo cumple el contrato de tópicos

El YAML de partida espera exactamente los tópicos del archivo `mqtt/contrato-topicos.md`. Si un nodo publica con otro tópico o formato, Home Assistant no mostrará datos aunque el broker los reciba.

**Acción** (suscripción a todo el entorno, desde la Raspberry Pi):

```bash
docker exec -it mosquitto mosquitto_sub -h localhost -u <mqtt_user> -P '<clave>' \
  -t '<ENTORNO>/#' -v
```

**Verificación por nodo**

| Nodo | Debe aparecer |
|---|---|
| 1 Ambiental | `<ENTORNO>/ambiental/tele/temperatura`, `.../humedad`, `.../iluminancia` con JSON `{"device","variable","value","unit","seq"}` |
| 2 Acceso | `<ENTORNO>/acceso/evento/lectura` al pasar una tarjeta; `.../estado/salida` |
| 3 Cargas | `<ENTORNO>/cargas/tele/corriente`, `.../estado/canal1`, `.../estado/canal2` |
| 4 Riego | `<ENTORNO>/riego/tele/humedad_suelo`, `.../caudal`, `.../estado/valvula`, `.../estado/modo` |
| 5 Seguridad | `<ENTORNO>/seguridad/estado/modo`, `.../estado/movimiento`, `.../estado/sirena` |
| Todos | `<ENTORNO>/<nodo>/disponibilidad` con `online` (retenido) |

**Prueba de última voluntad (LWT):** apaga un nodo y comprueba que aparezca `offline` en su tópico de disponibilidad. Esto es lo que hará que Home Assistant marque la entidad como "no disponible".

**Criterio de paso:** los cinco nodos publican `online`, la telemetría es JSON con el campo `value`, y los estados son texto simple (`ON`/`OFF`, `armado`, etc.). Si no, se corrige el firmware, no el YAML.

---

## Paso 2. Preparar la carpeta de configuración de Home Assistant

**Acción** (desde `~/servidor`, con el repositorio clonado al lado):

```bash
mkdir -p ha-config/packages
cp ../proyecto-integrador-iot-domotica/integracion/home-assistant/configuration.example.yaml ha-config/configuration.yaml
cp ../proyecto-integrador-iot-domotica/integracion/home-assistant/secrets.example.yaml ha-config/secrets.yaml
cp ../proyecto-integrador-iot-domotica/integracion/home-assistant/packages/*.yaml ha-config/packages/
printf '[]\n' > ha-config/automations.yaml
```

La última línea es necesaria porque `configuration.yaml` incluye `automations.yaml` (`automation: !include automations.yaml`) y Home Assistant da error si el archivo no existe. Si ya existía, no lo sobrescribas.

**Verificación**
- `ls ha-config/packages` muestra los cinco archivos `nodo_*.yaml`.
- `ha-config/secrets.yaml` no está dentro de ningún repositorio Git.

---

## Paso 3. Adaptar el entorno en los paquetes

Los paquetes traen el entorno `vivienda`. Si el tuyo es otro, reemplázalo en todos los archivos:

```bash
sed -i 's#vivienda/#restaurante/#g' ha-config/packages/*.yaml
```

**Verificación**

```bash
grep -h "state_topic\|command_topic\|availability_topic" ha-config/packages/*.yaml | sort -u | head -40
```

Cada tópico debe coincidir letra por letra con los observados en el Paso 1. Compara en especial mayúsculas, guiones bajos y el nombre del nodo.

**Si tus tópicos o cargas útiles difieren del contrato:** ajusta `state_topic`, `value_template` o los `payload_on`/`payload_off` en el paquete del nodo. Registra el cambio en `equipos/equipo-XX/servidor/home-assistant/packages/` y propón el ajuste por PR si es general.

---

## Paso 4. Validar la sintaxis y reiniciar

**Acción**

```bash
docker exec homeassistant python -m homeassistant --script check_config -c /config
docker restart homeassistant
```

(Alternativa en la interfaz: Herramientas para desarrolladores → YAML → Comprobar configuración.)

**Verificación**
- La comprobación termina sin errores.
- `docker logs --tail 50 homeassistant` no muestra errores de `packages` ni de `mqtt`.
- La interfaz vuelve a responder en el puerto 8123.

**Errores frecuentes:** sangría incorrecta en YAML, `automations.yaml` ausente, nombre de paquete duplicado.

---

## Paso 5. Habilitar la integración MQTT desde la interfaz

Las entidades definidas en YAML solo funcionan si la integración MQTT está configurada. Esta parte no se hace en archivos.

**Acción**
1. Ajustes → Dispositivos y servicios → Añadir integración → **MQTT**.
2. Broker: `localhost` (Home Assistant corre con `network_mode: host`, y el puerto 1883 está publicado en la Raspberry Pi). Si no conecta, usa `<IP_RPI>`.
3. Puerto: `1883`.
4. Usuario y clave: los mismos de `mosquitto_passwd` y de `secrets.h` de los nodos.
5. Enviar.

**Verificación**
- La integración queda como "Configurada", sin mensaje de error.
- En la tarjeta de MQTT, **Configurar → Escuchar un tema**: suscríbete a `<ENTORNO>/#` y espera un mensaje de un nodo; debe aparecer sin demora.

**Si no conecta:** error de autenticación indica clave distinta a la de `passwd`; "connection refused" indica broker detenido o puerto bloqueado.

---

## Paso 6. Comprobar que las entidades existen

**Acción:** Ajustes → Dispositivos y servicios → Entidades, y filtra por "MQTT". También sirve Herramientas para desarrolladores → Estados.

**Verificación esperada por nodo (nombres derivados de los paquetes del repositorio)**

| Nodo | Entidades |
|---|---|
| 1 Ambiental | `sensor.temperatura`, `sensor.humedad_relativa`, `sensor.iluminancia` |
| 2 Acceso | `sensor.ultimo_acceso`, `binary_sensor.salida_de_apertura`, `binary_sensor.puerta`, `button.apertura_remota` |
| 3 Cargas | `switch.carga_canal_1`, `switch.carga_canal_2`, `sensor.corriente_rms` |
| 4 Riego | Entidades de humedad del suelo, caudal, volumen, válvula y modo (ver `nodo_riego.yaml`) |
| 5 Seguridad | `binary_sensor.movimiento`, sirena, `select` de modo, sensor de estado (ver `nodo_seguridad.yaml`) |

Los identificadores exactos dependen de los `name` de cada paquete; confírmalos en la lista de entidades.

**Criterio de paso:** todas las entidades aparecen, ninguna muestra "no disponible" mientras su nodo está encendido, y los valores cambian con la realidad (por ejemplo, tapar el sensor de luz baja `sensor.iluminancia`).

Si una entidad figura como `unavailable` con el nodo encendido, el problema suele ser el tópico de disponibilidad (distinto a `<ENTORNO>/<nodo>/disponibilidad` o con un payload distinto de `online`).

---

## Paso 7. Verificar cada nodo extremo a extremo

Las pruebas siguen la matriz de `pruebas-aceptacion/matriz-e2e.md`. Un patrón mínimo:

| Nodo | Prueba | Resultado esperado |
|---|---|---|
| 1 | Calentar el sensor con la mano o tapar la luz | Valor en HA cambia en menos del periodo de publicación |
| 2 | Pasar tarjeta autorizada y otra no autorizada | `sensor.ultimo_acceso` pasa a `autorizado` y `denegado`; atributos con el JSON |
| 2 | Pulsar el botón "Apertura remota" | El nodo publica estado `ACTIVA` y luego `INACTIVA` |
| 3 | Alternar `switch.carga_canal_1` | El relé conmuta y el interruptor de HA refleja el estado que publica el firmware, no solo la orden |
| 3 | Conectar una carga | `sensor.corriente_rms` sube |
| 4 | Accionar la válvula desde HA | Cambian `estado/valvula` y `estado/modo`; con caudal se publica telemetría |
| 5 | Armar y mover algo frente al PIR | `binary_sensor.movimiento` pasa a encendido y el modo pasa a `alarma` |
| Todos | Apagar el nodo, esperar más de 60 s | Entidad en `unavailable` (por LWT y `expire_after`) |
| Todos | Reencender | Vuelve a `online` y a mostrar datos |

Para observar la orden y la respuesta en simultáneo, deja abierto `mosquitto_sub` del Paso 1 mientras operas desde HA.

---

## Paso 8. Integrar la cámara IP

La cámara no se configura por YAML ni por MQTT; el video no viaja por el broker.

**Acción**
1. Confirma en VLC la URL de trabajo, con el formato de `secrets.example.yaml`: `rtsp://USUARIO:CLAVE@<IP_CAMARA>:554/stream1` (la ruta final depende del fabricante).
2. Verifica que la cámara tenga IP fija o reserva DHCP.
3. En HA: Ajustes → Dispositivos y servicios → Añadir integración → **ONVIF** si la cámara lo soporta (usuario, clave, puerto indicado por el fabricante). Si no, **Generic Camera** con la URL RTSP como "Source" y formato de flujo `rtsp`.
4. La URL con credenciales se escribe en la propia integración. El `secrets.yaml` solo se aplica cuando la URL se referencia con `!secret` en un YAML, no al escribirla desde la interfaz.

**Verificación**
- La vista previa muestra video al guardar.
- En el panel, la tarjeta de la cámara se reproduce.
- Si la imagen aparece pero se detiene, prueba el subflujo de menor resolución (`stream2`) por la capacidad limitada de la Raspberry Pi 3.

**Reglas que se mantienen:** no abrir puertos en el router, orientar la cámara solo a la zona de prueba y ocultar IP, usuario y clave en las capturas de evidencia.

---

## Paso 9. Crear el panel

**Acción:** Panel → Editar → Añadir tarjeta.
- Tarjeta de entidades por nodo (nodos 1 a 4).
- Tarjeta de cámara y de estado de seguridad (nodo 5): vista de cámara, `select` de modo y sensor de movimiento.
- Historial para temperatura, humedad e iluminancia.

**Verificación:** las tarjetas muestran datos reales, y los controles (válvula, carga, apertura, modo) accionan el nodo correspondiente.

---

## Paso 10. Automatizaciones mínimas

El archivo `automatizaciones-ejemplo.yaml` trae reglas de referencia (temperatura alta, nodo no disponible, acceso denegado y otras). Ten en cuenta que usa nombres de entidad como `sensor.temperatura` o `switch.electrovalvula`, que pueden no coincidir con los tuyos.

**Acción**
1. Revisa en el Paso 6 los identificadores reales.
2. Ajusta `entity_id` y umbrales en el archivo.
3. Pega las reglas en `ha-config/automations.yaml`, sustituyendo el `[]` inicial, o créalas desde Ajustes → Automatizaciones.
4. Comprueba la sintaxis (Paso 4) y recarga las automatizaciones.

**Verificación:** fuerza cada condición (por ejemplo, baja el umbral de temperatura o apaga un nodo) y confirma que aparece la notificación en HA. Registra la hora del evento y la de la notificación.

---

## Paso 11. Evidencias y cierre en GitHub

Sigue el flujo del proyecto: issue de integración por nodo, rama `feature/<n>-integracion-<nodo>`, PR con evidencias.

| Evidencia | Contenido |
|---|---|
| Servidor | Salida de `docker compose ps` |
| MQTT | Captura de `mosquitto_sub` con los cinco nodos |
| Entidades | Lista de entidades MQTT |
| Panel | Captura con datos reales (ocultando IP y claves) |
| Pruebas | Matriz E2E diligenciada |
| Automatizaciones | Registro de una ejecución |
| Cámara | Captura de la tarjeta de cámara |

Guarda tus adaptaciones en `equipos/equipo-XX/servidor/`. No subas `secrets.yaml`, `passwd`, `.env` ni capturas con credenciales.

---

## Tabla de diagnóstico rápido

| Síntoma | Causa probable | Dónde revisar |
|---|---|---|
| El broker recibe datos pero HA no muestra entidades | Integración MQTT sin configurar, o paquetes sin cargar | Paso 5 y `packages:` en `configuration.yaml` |
| Entidades creadas con valor `unknown` | Tópico o `value_template` no coinciden con la carga útil | Pasos 1 y 3 |
| Entidades siempre `unavailable` | Tópico de disponibilidad distinto, o nodo sin LWT | Paso 1 |
| Sensor aparece y luego pasa a `unavailable` | `expire_after: 60` y el nodo publica con intervalo mayor | Reducir intervalo del nodo o subir `expire_after` |
| El interruptor cambia pero el relé no | La orden llega, pero el firmware no la aplica o publica estado en otro tópico | `mosquitto_sub` en `cmd/` y `estado/` |
| Error al reiniciar HA | YAML inválido o `automations.yaml` ausente | Paso 4 |
| Cámara con vista previa pero sin video continuo | Resolución alta o códec; carga de la Raspberry Pi | Subflujo de menor resolución |

---

## Resumen del orden

1. Servidor sano (Paso 0).
2. Nodos cumplen el contrato (Paso 1).
3. Archivos de HA copiados y adaptados (Pasos 2 y 3).
4. Sintaxis validada y reinicio (Paso 4).
5. Integración MQTT desde la interfaz (Paso 5).
6. Entidades verificadas y pruebas extremo a extremo (Pasos 6 y 7).
7. Cámara, panel y automatizaciones (Pasos 8 a 10).
8. Evidencias y PR (Paso 11).
