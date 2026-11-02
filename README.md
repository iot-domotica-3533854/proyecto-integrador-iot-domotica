# Proyecto integrador IoT y domótica

> Repositorio central de coordinación del proyecto integrador: guías, actividades por fases, espacios de evidencias, transferencia de conocimiento y control de versiones de los cinco nodos sensores/actuadores y de su integración con Raspberry Pi 3, Mosquitto y Home Assistant.

## Propósito

Diseñar, implementar, documentar e integrar una solución domótica educativa basada en nodos electrónicos, microcontroladores ESP32, comunicación MQTT y un servidor Raspberry Pi 3 con Docker, Mosquitto y Home Assistant.

El proyecto promueve el aprendizaje técnico mediante la construcción de prototipos, la documentación de procedimientos, el diagnóstico de fallos, la transferencia de conocimientos entre equipos y el control de versiones.

## Cómo está organizado este repositorio

| Carpeta | Para qué sirve | Quién la usa |
|---|---|---|
| [`docs/`](docs/) | Guía general, arquitectura común, cronograma, seguridad, rúbrica, protocolo de transferencia, glosario y flujo de trabajo en GitHub. Incluye los PDF de las seis guías. | Todos (lectura obligatoria) |
| [`nodos/`](nodos/) | Los cinco subproyectos técnicos. Cada nodo tiene README con la plantilla común de 9 secciones, actividades, firmware, hardware, pruebas, evidencias por hito y paquete de transferencia. | Equipo especialista de cada nodo (autor) y equipos receptores (consulta) |
| [`integracion/`](integracion/) | Configuración común de referencia: Docker, Mosquitto, contrato de tópicos MQTT, paquetes de Home Assistant, cámaras y pruebas de aceptación de extremo a extremo. | Todos los equipos en las fases 4 a 6 |
| [`equipos/`](equipos/) | Un espacio por equipo: ficha del entorno, roles, inventario, bitácora, evidencias por fase (H1–H6), réplicas de los nodos, configuración del servidor propio y entrega final. | Cada equipo en su carpeta |
| [`plantillas/`](plantillas/) | Plantillas en Markdown para bitácora, evidencias, pruebas, incidencias, transferencia, Pull Request, inventario, ficha de entorno, reflexión individual y banco de preguntas. | Todos (copiar, no editar el original) |
| [`evaluacion/`](evaluacion/) | Matriz de seguimiento docente, hoja de calificación, evidencia individual, banco de preguntas y guion de la demostración final. | Instructor y equipos |
| [`.github/`](.github/) | Formularios de Issues, plantilla de Pull Request, verificación automática, etiquetas y propietarios de código. | Automático / instructor |
| [`scripts/`](scripts/) | Utilidades: configuración de etiquetas e hitos en GitHub y verificación local de secretos y archivos pesados. | Instructor y equipos |

El mapa completo de carpetas con la descripción de cada una está en [`ESTRUCTURA.md`](ESTRUCTURA.md).

## Escenarios de aplicación

Cada equipo contextualiza la solución en uno de estos entornos:

- Vivienda.
- Restaurante.
- Tienda.
- Hospital, exclusivamente como simulación educativa.
- Laboratorio de electrónica.

## Subproyectos técnicos

| Nodo | Función | Componentes base | Carpeta |
|---|---|---|---|
| 1. Ambiental | Temperatura, humedad relativa e iluminación | DHT11, TSL2591 | [`nodos/nodo-01-ambiental`](nodos/nodo-01-ambiental/) |
| 2. Acceso | Lectura RFID y control de apertura simulada | RC522, dos tags, relé/indicador de baja tensión | [`nodos/nodo-02-acceso-rfid`](nodos/nodo-02-acceso-rfid/) |
| 3. Cargas | Conmutación de cargas de baja tensión y medición de corriente | Relé de dos canales, SCT013 con acondicionamiento | [`nodos/nodo-03-cargas-corriente`](nodos/nodo-03-cargas-corriente/) |
| 4. Riego | Humedad del suelo, caudal y control de válvula | Higrómetro capacitivo, YF-S401, electroválvula 12 V | [`nodos/nodo-04-riego-caudal`](nodos/nodo-04-riego-caudal/) |
| 5. Seguridad | Movimiento, cámara IP y señalización acústica | PIR HC-SR501, cámara IP, sirena 12 V | [`nodos/nodo-05-seguridad`](nodos/nodo-05-seguridad/) |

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
| 1. Inicio y especialización | Entorno, roles, inventario, arquitectura, riesgos | H1 | `equipos/equipo-XX/fase-1-inicio/` |
| 2. Nodo especialista | Firmware, montaje, validación local, guía reproducible | H2 | `nodos/nodo-XX-*/` (referencia) y `equipos/equipo-XX/fase-2-*` |
| 3. Transferencia y replicación | Presentación, reproducción por receptores, réplica de los 4 nodos | H3 | `nodos/*/transferencia/` y `equipos/equipo-XX/replicas/` |
| 4. Servidor e integración | Docker, Mosquitto, Home Assistant, cámara | H4 | `equipos/equipo-XX/servidor/` y `fase-4-*` |
| 5. Contextualización y pruebas | Panel, automatizaciones, pruebas de fallo y recuperación | H5 | `equipos/equipo-XX/fase-5-*` |
| 6. Validación y entrega | Aceptación, manual, presentación, evaluación individual | H6 | `equipos/equipo-XX/fase-6-*` y `evaluacion/` |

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

1. Consultar la guía general y el README del nodo o de la carpeta del equipo.
2. Crear o tomar un Issue para la tarea (formulario «Tarea», «Incidencia», «Entrega de hito» o «Transferencia»).
3. Crear una rama para cada cambio significativo: `equipo-XX/nodo-YY-descripcion-corta`.
4. Registrar las decisiones técnicas y las evidencias en la carpeta correspondiente.
5. Ejecutar las pruebas definidas antes de declarar un avance terminado.
6. Abrir un Pull Request hacia `main` usando la plantilla; enlazar el Issue (`Closes #N`).
7. Corregir las observaciones y solicitar aprobación.
8. Integrar el cambio en `main` cuando cumpla los criterios de aceptación. Al aprobar un hito, el instructor crea una etiqueta de versión (por ejemplo `eq01-H2`).

Guía paso a paso con comandos en [`docs/07_flujo_trabajo_github.md`](docs/07_flujo_trabajo_github.md).

## Inicio rápido por rol

**Instructor.** Completa la [lista de verificación de inicio](docs/09_lista_verificacion_inicio.md), publica el repositorio ([`docs/08_publicacion_y_administracion.md`](docs/08_publicacion_y_administracion.md)), ejecuta `scripts/configurar_github.sh` para crear etiquetas e hitos, protege `main`, invita a los equipos y asigna entorno y nodo especialista en [`equipos/README.md`](equipos/README.md).

**Equipo especialista.** Trabaja en `nodos/nodo-XX-*/` siguiendo `actividades.md`, registra evidencias por hito y prepara `transferencia/`.

**Equipo receptor.** Lee el paquete de transferencia del nodo, reproduce la prueba clave, registra el acta en `nodos/nodo-XX-*/transferencia/registro-transferencias.md` y documenta su réplica en `equipos/equipo-YY/replicas/`.

## Seguridad

No conectar cargas de red eléctrica directamente a GPIO. Utilizar interfaces de potencia adecuadas, fuentes apropiadas y protección para cargas inductivas. Verificar el acondicionamiento de señal antes de conectar sensores de corriente a entradas analógicas.

No publicar contraseñas, claves Wi-Fi, credenciales MQTT, credenciales de cámaras ni archivos de secretos. No exponer servicios de administración directamente a Internet. Ver [`SECURITY.md`](SECURITY.md) y [`docs/03_normas_de_seguridad.md`](docs/03_normas_de_seguridad.md).

## Criterio de éxito

El resultado final debe ser funcional, seguro, documentado, reproducible y transferible. Cada aprendiz debe poder explicar sus decisiones, integrar componentes, interpretar evidencias y diagnosticar fallos, además de demostrar el funcionamiento del sistema.

## Licencia

El código se publica bajo licencia MIT (ver [`LICENSE`](LICENSE)). La documentación puede ajustarse a la política de propiedad intelectual de la institución; si no se indica otra cosa, se sugiere CC BY 4.0. Las fichas técnicas de terceros no se redistribuyen en el repositorio: se enlazan en [`docs/fuentes/INDICE_FUENTES.md`](docs/fuentes/INDICE_FUENTES.md).
