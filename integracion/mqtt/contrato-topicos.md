# Contrato de tópicos MQTT

Versión 1.0. Todo nodo y toda configuración de Home Assistant deben respetar este contrato. Los cambios se proponen por PR con la etiqueta `integracion`.

## Convención

```
<entorno>/<nodo>/<tipo>/<nombre>
<entorno>/<nodo>/disponibilidad
```

| Segmento | Valores |
|---|---|
| `<entorno>` | `vivienda`, `restaurante`, `tienda`, `hospital`, `laboratorio` (minúsculas, sin tildes ni espacios) |
| `<nodo>` | `ambiental`, `acceso`, `cargas`, `riego`, `seguridad` |
| `<tipo>` | `tele` (medidas periódicas), `estado` (último estado conocido), `cmd` (órdenes hacia el nodo), `evento` (sucesos puntuales) |

## Reglas

| Regla | Detalle |
|---|---|
| Disponibilidad | Última voluntad (LWT) `offline`, retenida; al conectar el nodo publica `online`, retenido |
| Telemetría | JSON `{"device","variable","value","unit","seq"}`; no retenida; `seq` aumenta en cada envío para detectar pérdidas |
| Estado | Texto simple (`ON`/`OFF`, `armado`…), retenido, publicado por el firmware después de aplicar la acción |
| Órdenes | Texto simple; el nodo valida la orden y responde con el `estado` real. Una orden no es una confirmación |
| Eventos | JSON con `device` y campos propios; no retenidos |
| QoS | 0 para telemetría; 1 para órdenes y estados |
| Seguridad | Broker con usuario y clave; no se publican datos personales ni identificadores reales de tarjetas |

## Tópicos por nodo

### Nodo 1 · Medición de variables ambientales

| Tipo | Tópico | Carga útil (ejemplo) | Unidad | Frecuencia | Retenido |
|---|---|---|---|---|---|
| Telemetría | `<entorno>/ambiental/tele/temperatura` | `{"device":"ambiental_01","variable":"temperatura","value":24.6,"unit":"°C","seq":18}` | °C | Cada N s | No |
| Telemetría | `<entorno>/ambiental/tele/humedad` | `{"device":"ambiental_01","variable":"humedad","value":61,"unit":"%","seq":18}` | % | Cada N s | No |
| Telemetría | `<entorno>/ambiental/tele/iluminancia` | `{"device":"ambiental_01","variable":"iluminancia","value":320.5,"unit":"lx","seq":18}` | lx | Cada N s | No |
| Evento | `<entorno>/ambiental/evento/error` | `{"device":"ambiental_01","error":"dht11_sin_respuesta"}` | — | Al ocurrir | No |
| Disponibilidad | `<entorno>/ambiental/disponibilidad` | `online / offline (LWT)` | — | Al conectar / desconectar | Sí |

### Nodo 2 · Control de acceso RFID

| Tipo | Tópico | Carga útil (ejemplo) | Unidad | Frecuencia | Retenido |
|---|---|---|---|---|---|
| Evento | `<entorno>/acceso/evento/lectura` | `{"device":"acceso_01","tag":"tag_prueba_A","resultado":"autorizado","seq":7}` | — | Al leer | No |
| Estado | `<entorno>/acceso/estado/salida` | `ACTIVA / INACTIVA` | — | Al cambiar | Sí |
| Estado | `<entorno>/acceso/estado/puerta` | `ABIERTA / CERRADA (solo si hay sensor físico)` | — | Al cambiar | Sí |
| Orden | `<entorno>/acceso/cmd/salida` | `ABRIR (apertura remota con confirmación en HA)` | — | A demanda | No |
| Disponibilidad | `<entorno>/acceso/disponibilidad` | `online / offline (LWT)` | — | Al conectar / desconectar | Sí |

### Nodo 3 · Control de cargas y medición de corriente

| Tipo | Tópico | Carga útil (ejemplo) | Unidad | Frecuencia | Retenido |
|---|---|---|---|---|---|
| Orden | `<entorno>/cargas/cmd/canal1` | `ON / OFF` | — | A demanda | No |
| Estado | `<entorno>/cargas/estado/canal1` | `ON / OFF (estado aplicado por el firmware)` | — | Al cambiar y al conectar | Sí |
| Orden | `<entorno>/cargas/cmd/canal2` | `ON / OFF` | — | A demanda | No |
| Estado | `<entorno>/cargas/estado/canal2` | `ON / OFF` | — | Al cambiar y al conectar | Sí |
| Telemetría | `<entorno>/cargas/tele/corriente` | `{"device":"cargas_01","variable":"corriente","value":0.42,"unit":"A","seq":31}` | A (RMS) | Cada N s | No |
| Disponibilidad | `<entorno>/cargas/disponibilidad` | `online / offline (LWT)` | — | Al conectar / desconectar | Sí |

### Nodo 4 · Riego, humedad del suelo y caudal

| Tipo | Tópico | Carga útil (ejemplo) | Unidad | Frecuencia | Retenido |
|---|---|---|---|---|---|
| Telemetría | `<entorno>/riego/tele/humedad_suelo` | `{"device":"riego_01","variable":"humedad_suelo","value":38,"unit":"%","seq":12}` | % (orientativo) | Cada N s | No |
| Telemetría | `<entorno>/riego/tele/caudal` | `{"device":"riego_01","variable":"caudal","value":0.35,"unit":"L/min","seq":12}` | L/min | Durante riego | No |
| Telemetría | `<entorno>/riego/tele/volumen` | `{"device":"riego_01","variable":"volumen","value":1.2,"unit":"L","seq":12}` | L | Durante y al terminar | No |
| Orden | `<entorno>/riego/cmd/valvula` | `ON / OFF` | — | A demanda | No |
| Estado | `<entorno>/riego/estado/valvula` | `ON / OFF` | — | Al cambiar y al conectar | Sí |
| Estado | `<entorno>/riego/estado/modo` | `inactivo / riego / pausa / fallo` | — | Al cambiar | Sí |
| Disponibilidad | `<entorno>/riego/disponibilidad` | `online / offline (LWT)` | — | Al conectar / desconectar | Sí |

### Nodo 5 · Seguridad, cámara IP y alarma

| Tipo | Tópico | Carga útil (ejemplo) | Unidad | Frecuencia | Retenido |
|---|---|---|---|---|---|
| Evento | `<entorno>/seguridad/evento/movimiento` | `{"device":"seguridad_01","evento":"movimiento","modo":"armado","seq":5}` | — | Al detectar | No |
| Estado | `<entorno>/seguridad/estado/movimiento` | `ON / OFF` | — | Al cambiar | Sí |
| Estado | `<entorno>/seguridad/estado/modo` | `desarmado / armado / alarma` | — | Al cambiar | Sí |
| Orden | `<entorno>/seguridad/cmd/modo` | `desarmado / armado` | — | A demanda | No |
| Estado | `<entorno>/seguridad/estado/sirena` | `ON / OFF` | — | Al cambiar | Sí |
| Disponibilidad | `<entorno>/seguridad/disponibilidad` | `online / offline (LWT)` | — | Al conectar / desconectar | Sí |


## Ejemplo de payload de telemetría

```json
{"device":"ambiental_01","variable":"temperatura","value":24.6,"unit":"°C","seq":18}
```

En Home Assistant se extrae con `value_template: "{{ value_json.value }}"`.
