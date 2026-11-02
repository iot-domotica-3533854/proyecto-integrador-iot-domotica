# Nodo 1 · Medición de variables ambientales

> Mide temperatura, humedad relativa e iluminancia del entorno y las publica por MQTT para su visualización y automatización en Home Assistant.

| Dato | Valor |
|---|---|
| Equipo especialista inicial | `equipo-01` (confirmar en [`equipos/README.md`](../../equipos/README.md)) |
| Guía oficial | [`docs/guias/01_Guia_Nodo1_Ambiental.pdf`](../../docs/guias/01_Guia_Nodo1_Ambiental.pdf) |
| Nombre MQTT del nodo | `ambiental` |
| Paquete Home Assistant | [`integracion/home-assistant/packages/nodo_ambiental.yaml`](../../integracion/home-assistant/packages/nodo_ambiental.yaml) |
| Estado del nodo | Diseño · Validación local · Comunicación · Integración · Transferido (actualizar) |
| Versión transferida | `n01-v?.?` (tag de Git; completar al aprobar H2) |

## Cómo usar esta carpeta

| Ruta | Qué contiene | Quién la actualiza |
|---|---|---|
| [`actividades.md`](actividades.md) | Procedimiento semana a semana, hitos del nodo y preguntas orientadoras | Instructor (lectura para equipos) |
| [`criterios-aceptacion.md`](criterios-aceptacion.md) | Lista verificable para declarar el nodo terminado | Equipo especialista marca; instructor valida |
| [`bitacora.md`](bitacora.md) | Registro incremental de sesiones, decisiones y contribuciones | Equipo especialista, cada sesión |
| [`hardware/`](hardware/) | Diagrama de bloques, esquema, tabla de pines, lista de materiales, análisis de riesgos | Rol hardware |
| [`firmware/`](firmware/) | Proyecto PlatformIO de referencia (esqueleto de partida) | Rol firmware |
| [`pruebas/`](pruebas/) | Matriz de pruebas con casos precargados y resultados | Rol pruebas |
| [`evidencias/`](evidencias/) | Evidencias organizadas por los 5 hitos del nodo | Todos |
| [`transferencia/`](transferencia/) | Paquete de transferencia, preguntas frecuentes y actas de los receptores | Especialista y receptores |

Los equipos receptores no modifican esta carpeta salvo para añadir su acta en `transferencia/actas/` y una fila en `transferencia/registro-transferencias.md`. Su réplica se documenta en `equipos/equipo-YY/replicas/nodo-01-ambiental/`.

---

## 1. Propósito y alcance

Supervisar condiciones ambientales del entorno asignado (confort, conservación, condiciones de ensayo) con lecturas periódicas, validadas y con unidades, y alimentar reglas de automatización (alertas por umbral, control de iluminación).

Fuera del alcance del prototipo: Calibración metrológica certificada; control climático real (aire acondicionado, calefacción); registro histórico fuera de Home Assistant.

Entorno asignado al equipo especialista: `vivienda | restaurante | tienda | hospital (simulación) | laboratorio` (completar) y adaptación prevista: _(completar)_.

## 2. Componentes y requisitos

| Elemento | Referencia | Consideraciones |
|---|---|---|
| Tarjeta | ESP32 DOIT DevKit V1, ESP32-S2 o Wemos D1 mini (una) | Verificar GPIO y alimentación de la tarjeta elegida |
| Sensor de temperatura y humedad | DHT11 (Aosong) | Protocolo de un hilo propio; intervalo mínimo entre lecturas según ficha |
| Sensor de luz | TSL2591 (ams-OSRAM), módulo I2C | Bus I2C; verificar dirección y tensión del módulo |
| Varios | Protoboard, cables, cable USB de datos |  |
| Opcional | OLED 0,96 in (I2C) | No debe desplazar las funciones mínimas |

Fuentes técnicas de referencia (registrar fecha de consulta):

- [DHT11 product manual (Aosong)](https://media.digikey.com/pdf/Data%20Sheets/Adafruit%20PDFs/DHT11_ProdManual.pdf)
- [TSL2591 datasheet DS000338 (ams-OSRAM)](https://look.ams-osram.com/m/c901de8e97608f8/original/TSL2591-DS000338.pdf)
- [ESP32 Series Datasheet (Espressif)](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)

Inventario real utilizado (modelo exacto, cantidad, estado): ver [`hardware/lista-materiales.md`](hardware/lista-materiales.md).

## 3. Diseño

Decisiones que deben quedar justificadas con una fuente o una medición:

- Definir intervalo de muestreo compatible con el DHT11 y la necesidad del entorno.
- Definir rangos plausibles y criterio de lectura inválida (NaN, fuera de rango, sin respuesta I2C).
- Configurar ganancia y tiempo de integración del TSL2591 según la iluminación esperada; justificar la elección.
- Elegir pines I2C de la tarjeta y un GPIO para el DHT11 que no sea pin de arranque.

| Artefacto | Archivo |
|---|---|
| Diagrama de bloques | `hardware/diagramas/diagrama-bloques.png` (o `.drawio`, `.svg`) |
| Esquema eléctrico | `hardware/diagramas/esquema.png` (o archivo de KiCad/Fritzing) |
| Tabla de pines | [`hardware/tabla-pines.md`](hardware/tabla-pines.md) |
| Lista de materiales | [`hardware/lista-materiales.md`](hardware/lista-materiales.md) |
| Análisis de riesgos | [`hardware/analisis-riesgos.md`](hardware/analisis-riesgos.md) |

Tarjeta elegida y justificación: _(completar: ESP32 DOIT DevKit V1 / ESP32-S2 / Wemos D1, con la razón técnica)._

## 4. Implementación

1. Instale VS Code + extensión PlatformIO (o Arduino IDE 2.x). Ver [`firmware/README.md`](firmware/README.md).
2. Copie `firmware/include/secrets.example.h` como `firmware/include/secrets.h` y complete los datos de su red local. Este archivo no se sube.
3. Complete los pines en `firmware/include/config.h` según la tabla de pines y descomente `#define PINES_DEFINIDOS`.
4. Ajuste `ENTORNO` y `NODO_ID` en `config.h`.
5. Compile y cargue: `pio run -t upload` y abra el monitor: `pio device monitor -b 115200`.
6. Registre en la bitácora la versión de las bibliotecas (`pio pkg list`) y el commit cargado.

## 5. Comunicación

Convención: `<entorno>/ambiental/<tipo>/<nombre>`. Contrato común: [`integracion/mqtt/contrato-topicos.md`](../../integracion/mqtt/contrato-topicos.md).

| Tipo | Tópico | Payload de ejemplo | Unidad | Frecuencia | Retain |
|---|---|---|---|---|---|
| Telemetría | `<entorno>/ambiental/tele/temperatura` | `{"device":"ambiental_01","variable":"temperatura","value":24.6,"unit":"°C","seq":18}` | °C | Cada N s | No |
| Telemetría | `<entorno>/ambiental/tele/humedad` | `{"device":"ambiental_01","variable":"humedad","value":61,"unit":"%","seq":18}` | % | Cada N s | No |
| Telemetría | `<entorno>/ambiental/tele/iluminancia` | `{"device":"ambiental_01","variable":"iluminancia","value":320.5,"unit":"lx","seq":18}` | lx | Cada N s | No |
| Evento | `<entorno>/ambiental/evento/error` | `{"device":"ambiental_01","error":"dht11_sin_respuesta"}` | — | Al ocurrir | No |
| Disponibilidad | `<entorno>/ambiental/disponibilidad` | online / offline (LWT) | — | Al conectar / desconectar | Sí |

Disponibilidad: el nodo se conecta con LWT `offline` (retenido) y publica `online` al conectar. Un dato retenido no garantiza que el sensor siga conectado: Home Assistant usa `availability_topic` y `expire_after` cuando aplica.

## 6. Pruebas

Pruebas mínimas de aceptación de la guía:

- Temperatura y humedad se actualizan con el intervalo definido y se muestran con unidades.
- La iluminación se obtiene del TSL2591 y responde a cambios observables de luz.
- Los valores inválidos o la desconexión del sensor se identifican sin bloquear el nodo.
- Los mensajes MQTT llegan al broker y se representan en Home Assistant.
- El nodo se recupera de una pérdida de conexión o documenta claramente la intervención requerida.

Pruebas específicas: Comparar lecturas en al menos dos condiciones reproducibles; registrar intervalo, estabilidad y valores ausentes. No afirmar calibración certificada.

Los casos detallados (normales, límites, fallos de comunicación, reinicio y recuperación) están precargados en [`pruebas/matriz-pruebas.md`](pruebas/matriz-pruebas.md).

## 7. Evidencias

Organizadas por hito del nodo en [`evidencias/`](evidencias/): fotografías del montaje real, mediciones, registros del monitor serie, capturas del broker y de Home Assistant. Convención de nombres: `AAAAMMDD_eq01_n01_hZ_descripcion.ext`.

## 8. Transferencia

Paquete en [`transferencia/`](transferencia/): instrucciones para replicar, problemas conocidos, preguntas frecuentes y actas de los equipos receptores. Protocolo: [`docs/05_protocolo_transferencia.md`](../../docs/05_protocolo_transferencia.md).

## 9. Criterios de aceptación

Lista verificable en [`criterios-aceptacion.md`](criterios-aceptacion.md). El nodo se declara terminado solo cuando todos los criterios están marcados con su evidencia y el instructor lo aprueba (tag `n01-v1.0`).

## Seguridad y límites

No exceder los límites eléctricos de los sensores ni de los GPIO. Verificar tensiones y buses antes de alimentar. Normas generales: [`docs/03_normas_de_seguridad.md`](../../docs/03_normas_de_seguridad.md).
