# Nodo 4 · Riego, humedad del suelo y caudal

> Mide la humedad del sustrato, acciona una electroválvula de 12 V mediante etapa de potencia y contabiliza caudal y volumen con un YF-S401, con automatización local segura.

| Dato | Valor |
|---|---|
| Equipo especialista inicial | `equipo-04` (confirmar en [`equipos/README.md`](../../equipos/README.md)) |
| Guía oficial | [`docs/guias/04_Guia_Nodo4_Riego.pdf`](../../docs/guias/04_Guia_Nodo4_Riego.pdf) |
| Nombre MQTT del nodo | `riego` |
| Paquete Home Assistant | [`integracion/home-assistant/packages/nodo_riego.yaml`](../../integracion/home-assistant/packages/nodo_riego.yaml) |
| Estado del nodo | Diseño · Validación local · Comunicación · Integración · Transferido (actualizar) |
| Versión transferida | `n04-v?.?` (tag de Git; completar al aprobar H2) |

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

Los equipos receptores no modifican esta carpeta salvo para añadir su acta en `transferencia/actas/` y una fila en `transferencia/registro-transferencias.md`. Su réplica se documenta en `equipos/equipo-YY/replicas/nodo-04-riego-caudal/`.

---

## 1. Propósito y alcance

Automatizar el riego del entorno (plantas ornamentales, huerta simulada, plantas exteriores, jardín, ensayo de calibración) con umbrales justificados, histéresis, tiempo máximo y cierre seguro aunque el servidor no responda.

Fuera del alcance del prototipo: Riego de instalaciones reales sin supervisión; medición certificada de consumo de agua; uso de agua cerca de electrónica sin protección.

Entorno asignado al equipo especialista: `vivienda | restaurante | tienda | hospital (simulación) | laboratorio` (completar) y adaptación prevista: _(completar)_.

## 2. Componentes y requisitos

| Elemento | Referencia | Consideraciones |
|---|---|---|
| Tarjeta | ESP32 | Verificar ADC y entradas para conteo de pulsos |
| Sensor de humedad | Higrómetro capacitivo anticorrosivo V1.2 (YL-69 opcional para comparación) | Caracterizar en el sustrato real |
| Caudalímetro | YF-S401 | Factor de pulsos a calibrar con volumen conocido; verificar nivel de la señal |
| Actuador | Electroválvula de 12 V | Nunca desde GPIO |
| Etapa de potencia | Relé o MOSFET con protección contra transitorios inductivos | Diodo de rueda libre |
| Fuente | Fuente de 12 V dimensionada | Separada de la alimentación lógica; masa común si corresponde |
| Hidráulica | Circuito de prueba, recipiente graduado, bandeja | Control de fugas |

Fuentes técnicas de referencia (registrar fecha de consulta):

- [Capacitive Soil Moisture Sensor V1.2 datasheet](https://ecrobotics.cl/wp-content/uploads/2024/08/4.14-Sensor-de-Humedad-de-Suelo-Capacitivo-V1.2-Datasheet.pdf)
- [YF-S401 water flow sensor datasheet](https://datasheet.sisoog.com/file/7a657573/datasheet/f8b54802a1169f0971c4831cc6404197681497a1.pdf)
- [EAO Product Information Series 84 (cargas inductivas, diodo de rueda libre)](https://www.farnell.com/datasheets/1749134.pdf)

Inventario real utilizado (modelo exacto, cantidad, estado): ver [`hardware/lista-materiales.md`](hardware/lista-materiales.md).

## 3. Diseño

Decisiones que deben quedar justificadas con una fuente o una medición:

- Máquina de estados: inactivo, riego, pausa y fallo.
- Umbrales de humedad con histéresis, tiempo máximo de riego y condiciones de parada (sin flujo durante riego).
- Conteo de pulsos por interrupción; conversión a caudal y volumen con factor calibrado.
- Qué valores sobreviven a un reinicio y cómo se restablece el contador de volumen.
- Esquema eléctrico e hidráulico separados y referenciados.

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

Convención: `<entorno>/riego/<tipo>/<nombre>`. Contrato común: [`integracion/mqtt/contrato-topicos.md`](../../integracion/mqtt/contrato-topicos.md).

| Tipo | Tópico | Payload de ejemplo | Unidad | Frecuencia | Retain |
|---|---|---|---|---|---|
| Telemetría | `<entorno>/riego/tele/humedad_suelo` | `{"device":"riego_01","variable":"humedad_suelo","value":38,"unit":"%","seq":12}` | % (orientativo) | Cada N s | No |
| Telemetría | `<entorno>/riego/tele/caudal` | `{"device":"riego_01","variable":"caudal","value":0.35,"unit":"L/min","seq":12}` | L/min | Durante riego | No |
| Telemetría | `<entorno>/riego/tele/volumen` | `{"device":"riego_01","variable":"volumen","value":1.2,"unit":"L","seq":12}` | L | Durante y al terminar | No |
| Orden | `<entorno>/riego/cmd/valvula` | ON / OFF | — | A demanda | No |
| Estado | `<entorno>/riego/estado/valvula` | ON / OFF | — | Al cambiar y al conectar | Sí |
| Estado | `<entorno>/riego/estado/modo` | inactivo / riego / pausa / fallo | — | Al cambiar | Sí |
| Disponibilidad | `<entorno>/riego/disponibilidad` | online / offline (LWT) | — | Al conectar / desconectar | Sí |

Disponibilidad: el nodo se conecta con LWT `offline` (retenido) y publica `online` al conectar. Un dato retenido no garantiza que el sensor siga conectado: Home Assistant usa `availability_topic` y `expire_after` cuando aplica.

## 6. Pruebas

Pruebas mínimas de aceptación de la guía:

- El sensor distingue condiciones secas y húmedas en una prueba repetible.
- La electroválvula se activa y desactiva mediante interfaz eléctrica adecuada.
- El caudalímetro genera pulsos y el volumen calculado se compara con una referencia.
- El riego se detiene al llegar al tiempo máximo o ante la condición anómala definida.
- El nodo mantiene una condición segura si se pierde MQTT o se reinicia el servidor.

Pruebas específicas: Caracterizar el sensor en el sustrato real; calibrar pulsos del YF-S401 con volumen conocido. Incorporar histéresis, tiempo máximo, cierre ante fallo y operación local segura si MQTT cae.

Los casos detallados (normales, límites, fallos de comunicación, reinicio y recuperación) están precargados en [`pruebas/matriz-pruebas.md`](pruebas/matriz-pruebas.md).

## 7. Evidencias

Organizadas por hito del nodo en [`evidencias/`](evidencias/): fotografías del montaje real, mediciones, registros del monitor serie, capturas del broker y de Home Assistant. Convención de nombres: `AAAAMMDD_eq04_n04_hZ_descripcion.ext`.

## 8. Transferencia

Paquete en [`transferencia/`](transferencia/): instrucciones para replicar, problemas conocidos, preguntas frecuentes y actas de los equipos receptores. Protocolo: [`docs/05_protocolo_transferencia.md`](../../docs/05_protocolo_transferencia.md).

## 9. Criterios de aceptación

Lista verificable en [`criterios-aceptacion.md`](criterios-aceptacion.md). El nodo se declara terminado solo cuando todos los criterios están marcados con su evidencia y el instructor lo aprueba (tag `n04-v1.0`).

## Seguridad y límites

No accionar electroválvulas directamente desde GPIO. Dimensionar fuente y etapa de potencia, proteger transitorios y controlar el agua para evitar fugas. Normas generales: [`docs/03_normas_de_seguridad.md`](../../docs/03_normas_de_seguridad.md).
