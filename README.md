# Proyecto integrador IoT y domótica

> Repositorio central de coordinación del proyecto integrador en la organización [`iot-domotica-3533854`](https://github.com/iot-domotica-3533854): guías, actividades por fases, plantillas, evaluación y control de versiones de los cinco nodos sensores/actuadores y de su integración con Raspberry Pi 3, Mosquitto y Home Assistant. El trabajo de los equipos se realiza en los repositorios de nodo.

## Propósito

Diseñar, implementar, documentar e integrar una solución domótica educativa basada en nodos electrónicos, microcontroladores ESP32, comunicación MQTT y un servidor Raspberry Pi 3 con Docker, Mosquitto y Home Assistant.

El proyecto promueve el aprendizaje técnico mediante la construcción de prototipos, la documentación de procedimientos, el diagnóstico de fallos, la transferencia de conocimientos entre equipos y el control de versiones.

## Repositorios de la organización

El trabajo está distribuido en seis repositorios. Este es el repositorio oficial de coordinación; cada equipo trabaja en el repositorio de su nodo.

| Repositorio | Contenido | Escritura |
|---|---|---|
| [`proyecto-integrador-iot-domotica`](https://github.com/iot-domotica-3533854/proyecto-integrador-iot-domotica) (este repositorio) | Guías, arquitectura común, integración de referencia, plantillas y evaluación | Instructor |
| [`nodo-01-ambiental`](https://github.com/iot-domotica-3533854/nodo-01-ambiental) | Subproyecto del nodo 1 y gestión del equipo-01 | equipo-01 |
| [`nodo-02-acceso-rfid`](https://github.com/iot-domotica-3533854/nodo-02-acceso-rfid) | Subproyecto del nodo 2 y gestión del equipo-02 | equipo-02 |
| [`nodo-03-cargas-corriente`](https://github.com/iot-domotica-3533854/nodo-03-cargas-corriente) | Subproyecto del nodo 3 y gestión del equipo-03 | equipo-03 |
| [`nodo-04-riego-caudal`](https://github.com/iot-domotica-3533854/nodo-04-riego-caudal) | Subproyecto del nodo 4 y gestión del equipo-04 | equipo-04 |
| [`nodo-05-seguridad`](https://github.com/iot-domotica-3533854/nodo-05-seguridad) | Subproyecto del nodo 5 y gestión del equipo-05 | equipo-05 |

## Cómo está organizado este repositorio

| Carpeta | Para qué sirve | Quién la usa |
|---|---|---|
| [`docs/`](docs/) | Guía general, arquitectura común, cronograma, seguridad, rúbrica, protocolo de transferencia, glosario y flujo de trabajo en GitHub. Incluye los PDF de las seis guías. | Todos (lectura obligatoria) |
| [`integracion/`](integracion/) | Configuración común de referencia: Docker, Mosquitto, contrato de tópicos MQTT, paquetes de Home Assistant, cámaras y pruebas de aceptación de extremo a extremo. | Todos los equipos en las fases 4 a 6 (lectura y copia) |
| [`plantillas/`](plantillas/) | Plantillas en Markdown para bitácora, evidencias, pruebas, incidencias, transferencia, Pull Request, inventario, ficha de entorno, reflexión individual y banco de preguntas. | Todos (copiar al repositorio de nodo, no editar el original) |
| [`evaluacion/`](evaluacion/) | Matriz de seguimiento docente, hoja de calificación, evidencia individual, banco de preguntas y guion de la demostración final. | Instructor y equipos |
| [`.github/`](.github/) | Formularios de Issues, plantilla de Pull Request, verificación automática, etiquetas y propietarios de código. | Automático / instructor |
| [`scripts/`](scripts/) | Utilidades: configuración de etiquetas e hitos en GitHub y verificación local de secretos y archivos pesados. | Instructor y equipos |

El mapa completo de carpetas con la descripción de cada una está en [`ESTRUCTURA.md`](ESTRUCTURA.md).

## Escenarios de aplicación

Cada equipo contextualiza la solución en uno de estos entornos: Hospital, Hotel, Restaurante, Laboratorio y Supermercado. La asignación se define en la tabla siguiente.

## Asignación de equipos y nodos

| Equipo | Entorno | Nodo especialista | Integrantes (usuarios GitHub) | Recibe transferencia de |
|---|---|---|---|---|
| [equipo-01](https://github.com/iot-domotica-3533854/nodo-01-ambiental) | Hospital | [Nodo 1 · Ambiental](https://github.com/iot-domotica-3533854/nodo-01-ambiental) | BurbanoQ, Chamorro, Delgado | equipos 02, 03, 04, 05 |
| [equipo-02](https://github.com/iot-domotica-3533854/nodo-02-acceso-rfid) | Hotel | [Nodo 2 · Acceso RFID](https://github.com/iot-domotica-3533854/nodo-02-acceso-rfid) | BurbanoV, Maigual, Quiñones, Miramag | equipos 01, 03, 04, 05 |
| [equipo-03](https://github.com/iot-domotica-3533854/nodo-03-cargas-corriente) | Restaurante | [Nodo 3 · Cargas y corriente](https://github.com/iot-domotica-3533854/nodo-03-cargas-corriente) | Chicaiza, España, Pimienta, Solarte | equipos 01, 02, 04, 05 |
| [equipo-04](https://github.com/iot-domotica-3533854/nodo-04-riego-caudal) | Laboratorio | [Nodo 4 · Riego y caudal](https://github.com/iot-domotica-3533854/nodo-04-riego-caudal) | Cabrera, Guevara, Salazar, Rosero | equipos 01, 02, 03, 05 |
| [equipo-05](https://github.com/iot-domotica-3533854/nodo-05-seguridad) | Supermercado | [Nodo 5 · Seguridad](https://github.com/iot-domotica-3533854/nodo-05-seguridad) | Altamirano, Lopez, Palacios | equipos 01, 02, 03, 04 |

Si el instructor cambia la correspondencia equipo–nodo, debe actualizar esta tabla y el README del repositorio de nodo afectado.

## Subproyectos técnicos

| Nodo | Función | Componentes base | Repositorio |
|---|---|---|---|
| 1. Ambiental | Temperatura, humedad relativa e iluminación | DHT11, TSL2591 | [`nodo-01-ambiental`](https://github.com/iot-domotica-3533854/nodo-01-ambiental) |
| 2. Acceso | Lectura RFID y control de apertura simulada | RC522, dos tags, relé/indicador de baja tensión | [`nodo-02-acceso-rfid`](https://github.com/iot-domotica-3533854/nodo-02-acceso-rfid) |
| 3. Cargas | Conmutación de cargas de baja tensión y medición de corriente | Relé de dos canales, SCT013 con acondicionamiento | [`nodo-03-cargas-corriente`](https://github.com/iot-domotica-3533854/nodo-03-cargas-corriente) |
| 4. Riego | Humedad del suelo, caudal y control de válvula | Higrómetro capacitivo, YF-S401, electroválvula 12 V | [`nodo-04-riego-caudal`](https://github.com/iot-domotica-3533854/nodo-04-riego-caudal) |
| 5. Seguridad | Movimiento, cámara IP y señalización acústica | PIR HC-SR501, cámara IP, sirena 12 V | [`nodo-05-seguridad`](https://github.com/iot-domotica-3533854/nodo-05-seguridad) |

## Arquitectura común

```mermaid
flowchart LR
  subgraph Nodos ESP32
    N1[Nodo 1 Ambiental]
    N2[Nodo 2 Acceso RFID]
    N3[Nodo 3 Cargas]
    N4[Nodo 4 Riego]
    N5[Nodo 5 Seguridad]
  end
  subgraph RPi[Raspberry Pi 3 · Docker]
    MQ[(Mosquitto)]
    HA[Home Assistant]
  end
  CAM[Cámara IP]
  CEL[Celular / navegador LAN]
  N1 & N2 & N3 & N4 & N5 -- Wi-Fi / MQTT --> MQ
  MQ <--> HA
  CAM -- RTSP / ONVIF --> HA
  HA --> CEL
```

- ESP32 y sensores/actuadores para adquisición y control local.
- Wi-Fi y MQTT para intercambio de telemetría, estados, órdenes y eventos.
- Mosquitto como intermediario de mensajes.
- Raspberry Pi 3 (sistema operativo de 64 bits) como servidor de integración.
- Home Assistant para visualización y automatización.
- Cámara IP mediante una integración de vídeo compatible; el vídeo no se transporta por MQTT.

Detalle en [`docs/01_arquitectura_comun.md`](docs/01_arquitectura_comun.md) y contrato de tópicos en [`integracion/mqtt/contrato-topicos.md`](integracion/mqtt/contrato-topicos.md).

## Organización del trabajo

Cada equipo inicia especializándose en un nodo. Después de validar y documentar el prototipo, transfiere su conocimiento a los demás equipos. Cada equipo implementa los cuatro nodos restantes e integra la solución completa en su propio servidor.

| Fase | Trabajo principal | Hito | Dónde se registra |
|---|---|---|---|
| 1. Inicio y especialización | Entorno, roles, inventario, arquitectura, riesgos | H1 | Repositorio de su nodo → `gestion-equipo/fase-1-inicio/` |
| 2. Nodo especialista | Firmware, montaje, validación local, guía reproducible | H2 | Repositorio de su nodo → `desarrollo/` y `gestion-equipo/fase-2-*` |
| 3. Transferencia y replicación | Presentación, reproducción por receptores, réplica de los 4 nodos | H3 | Especialista → `desarrollo/transferencia/`; receptor → `gestion-equipo/replicas/` en su propio repositorio |
| 4. Servidor e integración | Docker, Mosquitto, Home Assistant, cámara | H4 | Repositorio de su nodo → `gestion-equipo/servidor/` y `fase-4-*` |
| 5. Contextualización y pruebas | Panel, automatizaciones, pruebas de fallo y recuperación | H5 | Repositorio de su nodo → `gestion-equipo/fase-5-*` |
| 6. Validación y entrega | Aceptación, manual, presentación, evaluación individual | H6 | Repositorio de su nodo → `gestion-equipo/fase-6-*`; evaluación en `evaluacion/` de este repositorio |

Regla de cierre: una fase no se considera terminada solo porque el prototipo funciona. Debe existir evidencia suficiente para que otro equipo pueda reproducir, verificar y comprender el resultado.

## Evidencias obligatorias

Cada equipo debe registrar:

- Inventario y decisiones de diseño.
- Diagramas de conexión y tabla de pines.
- Firmware y configuración versionados.
- Pruebas funcionales y resultados.
- Fotografías, capturas de pantalla y vídeos breves cuando aporten valor.
- Incidencias, diagnóstico, correcciones y recuperación.
- Transferencias recibidas y realizadas.
- Integración MQTT y Home Assistant.
- Manual reproducible y demostración final.

Las reglas de nombres, tamaños y formatos están en [`plantillas/plantilla-evidencias.md`](plantillas/plantilla-evidencias.md).

## Flujo de trabajo

El flujo se aplica en el repositorio de nodo correspondiente:

1. Consultar la guía general (este repositorio) y el README del repositorio de nodo.
2. Crear o tomar un Issue para la tarea (formulario «Tarea», «Incidencia», «Entrega de hito» o «Transferencia»).
3. Crear una rama para cada cambio significativo: `equipo-XX/nodo-YY-descripcion-corta`.
4. Registrar las decisiones técnicas y las evidencias en la carpeta correspondiente del repositorio de nodo.
5. Ejecutar las pruebas definidas antes de declarar un avance terminado.
6. Abrir un Pull Request hacia `main` usando la plantilla; enlazar el Issue (`Closes #N`).
7. Corregir las observaciones y solicitar aprobación.
8. Integrar el cambio en `main` cuando cumpla los criterios de aceptación. Al aprobar un hito, el instructor crea una etiqueta de versión en el repositorio del nodo (por ejemplo `eq01-H2`).

Guía paso a paso con comandos en [`docs/07_flujo_trabajo_github.md`](docs/07_flujo_trabajo_github.md).

## Transferencia y réplicas

El protocolo completo está en `docs/`; el flujo resumido es:

1. El equipo especialista prepara el paquete de transferencia en `desarrollo/transferencia/` de su repositorio: guía reproducible, preguntas frecuentes, prueba clave y `registro-transferencias.md`.
2. Cada equipo receptor lee el paquete, reproduce la prueba clave y documenta la réplica y su acta en su propio repositorio: `gestion-equipo/replicas/nodo-YY-*/acta-transferencia.md`.
3. El receptor notifica al especialista mediante un Issue en el repositorio del nodo.
4. El especialista registra la transferencia recibida en `registro-transferencias.md`, con el enlace al acta del receptor.
5. El instructor verifica el hito H3 en ambos repositorios.

## Inicio rápido por rol

**Instructor.** Completa la [lista de verificación de inicio](docs/09_lista_verificacion_inicio.md), publica los seis repositorios ([`docs/08_publicacion_y_administracion.md`](docs/08_publicacion_y_administracion.md)), ejecuta `scripts/configurar_github.sh` en cada repositorio para crear etiquetas e hitos, copia `.github/` (formularios de Issues, plantilla de Pull Request y CODEOWNERS) a cada repositorio de nodo, invita a los equipos y completa la tabla de asignación de este README. La protección de `main` se activa cuando la organización tenga GitHub Team; hasta entonces se aplica como regla de trabajo.

**Equipo especialista.** Trabaja en `desarrollo/` del repositorio de su nodo siguiendo `actividades.md`, registra evidencias por hito en `gestion-equipo/` y prepara `desarrollo/transferencia/`.

**Equipo receptor.** Lee el paquete de transferencia en el repositorio del nodo, reproduce la prueba clave, documenta su réplica y el acta en `gestion-equipo/replicas/` de su propio repositorio y notifica al especialista con un Issue.

## Seguridad

No conectar cargas de red eléctrica directamente a GPIO. Utilizar interfaces de potencia adecuadas, fuentes apropiadas y protección para cargas inductivas. Verificar el acondicionamiento de señal antes de conectar sensores de corriente a entradas analógicas.

No publicar contraseñas, claves Wi-Fi, credenciales MQTT, credenciales de cámaras ni archivos de secretos. No exponer servicios de administración directamente a Internet. Ver [`SECURITY.md`](SECURITY.md) y [`docs/03_normas_de_seguridad.md`](docs/03_normas_de_seguridad.md).

## Criterio de éxito

El resultado final debe ser funcional, seguro, documentado, reproducible y transferible. Cada aprendiz debe poder explicar sus decisiones, integrar componentes, interpretar evidencias y diagnosticar fallos, además de demostrar el funcionamiento del sistema.

## Licencia

El código se publica bajo licencia MIT (ver [`LICENSE`](LICENSE)). La documentación puede ajustarse a la política de propiedad intelectual de la institución; si no se indica otra cosa, se sugiere CC BY 4.0. Las fichas técnicas de terceros no se redistribuyen en el repositorio: se enlazan en [`docs/fuentes/INDICE_FUENTES.md`](docs/fuentes/INDICE_FUENTES.md).
