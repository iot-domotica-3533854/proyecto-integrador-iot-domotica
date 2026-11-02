# Nodo 5 · Seguridad, cámara IP y alarma

> Detecta movimiento con un PIR, gestiona los modos armado/desarmado/alarma, acciona una sirena de 12 V mediante etapa de potencia, integra la cámara IP en Home Assistant y genera reportes de eventos.

| Dato | Valor |
|---|---|
| Equipo especialista inicial | `equipo-05` (confirmar en [`equipos/README.md`](../../equipos/README.md)) |
| Guía oficial | [`docs/guias/05_Guia_Nodo5_Seguridad.pdf`](../../docs/guias/05_Guia_Nodo5_Seguridad.pdf) |
| Nombre MQTT del nodo | `seguridad` |
| Paquete Home Assistant | [`integracion/home-assistant/packages/nodo_seguridad.yaml`](../../integracion/home-assistant/packages/nodo_seguridad.yaml) |
| Estado del nodo | Diseño · Validación local · Comunicación · Integración · Transferido (actualizar) |
| Versión transferida | `n05-v?.?` (tag de Git; completar al aprobar H2) |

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

Los equipos receptores no modifican esta carpeta salvo para añadir su acta en `transferencia/actas/` y una fila en `transferencia/registro-transferencias.md`. Su réplica se documenta en `equipos/equipo-YY/replicas/nodo-05-seguridad/`.

---

## 1. Propósito y alcance

Detectar y reportar eventos de seguridad del entorno (alarma nocturna, fuera de horario, tras cierre, zona restringida simulada, área de equipos), con registro de eventos, acceso a vídeo y comportamiento definido aunque el servidor no esté disponible.

Fuera del alcance del prototipo: Sistema de alarma certificado; transporte de vídeo por MQTT; protección real de personas o bienes; grabación continua de personas sin consentimiento.

Entorno asignado al equipo especialista: `vivienda | restaurante | tienda | hospital (simulación) | laboratorio` (completar) y adaptación prevista: _(completar)_.

## 2. Componentes y requisitos

| Elemento | Referencia | Consideraciones |
|---|---|---|
| Tarjeta | ESP32 |  |
| Sensor | PIR HC-SR501 | Tiempo de estabilización, retención y sensibilidad ajustables |
| Actuador | Sirena de 12 V | Nunca desde GPIO; avisar antes de pruebas sonoras |
| Etapa de potencia | Relé adicional o MOSFET con protección |  |
| Fuente | Fuente de 12 V dimensionada |  |
| Vídeo | Cámara IP con fuente propia (RTSP/ONVIF) | Reserva DHCP por MAC; credenciales fuera del repositorio |
| Opcional | ESP32-CAM (extensión rotativa) | No es requisito de aprobación |

Fuentes técnicas de referencia (registrar fecha de consulta):

- [HC-SR501 PIR motion sensor datasheet (Tayda)](https://www.taydaelectronics.com/datasheets/files/A-4432.pdf)
- [EAO Product Information Series 84 (cargas inductivas, diodo de rueda libre)](https://www.farnell.com/datasheets/1749134.pdf)
- Documentación del fabricante de la cámara IP exacta

Inventario real utilizado (modelo exacto, cantidad, estado): ver [`hardware/lista-materiales.md`](hardware/lista-materiales.md).

## 3. Diseño

Decisiones que deben quedar justificadas con una fuente o una medición:

- Estados del sistema: desarmado, armado, alarma (y ventana de entrada/salida si aplica).
- Temporizadores: estabilización del PIR, duración máxima de sirena, prevención de alarmas repetitivas.
- Política de armado/desarmado (local, desde Home Assistant, por horario).
- Comportamiento local definido cuando el servidor o la red no están disponibles.
- Integración de la cámara por su protocolo; reserva de IP y gestión de credenciales.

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

Convención: `<entorno>/seguridad/<tipo>/<nombre>`. Contrato común: [`integracion/mqtt/contrato-topicos.md`](../../integracion/mqtt/contrato-topicos.md).

| Tipo | Tópico | Payload de ejemplo | Unidad | Frecuencia | Retain |
|---|---|---|---|---|---|
| Evento | `<entorno>/seguridad/evento/movimiento` | `{"device":"seguridad_01","evento":"movimiento","modo":"armado","seq":5}` | — | Al detectar | No |
| Estado | `<entorno>/seguridad/estado/movimiento` | ON / OFF | — | Al cambiar | Sí |
| Estado | `<entorno>/seguridad/estado/modo` | desarmado / armado / alarma | — | Al cambiar | Sí |
| Orden | `<entorno>/seguridad/cmd/modo` | desarmado / armado | — | A demanda | No |
| Estado | `<entorno>/seguridad/estado/sirena` | ON / OFF | — | Al cambiar | Sí |
| Disponibilidad | `<entorno>/seguridad/disponibilidad` | online / offline (LWT) | — | Al conectar / desconectar | Sí |

Disponibilidad: el nodo se conecta con LWT `offline` (retenido) y publica `online` al conectar. Un dato retenido no garantiza que el sensor siga conectado: Home Assistant usa `availability_topic` y `expire_after` cuando aplica.

## 6. Pruebas

Pruebas mínimas de aceptación de la guía:

- El PIR detecta movimiento tras el tiempo de estabilización previsto.
- El armado/desarmado cambia el comportamiento de alarma de forma verificable.
- La sirena funciona desde una fuente y etapa de potencia adecuadas y se detiene según la lógica definida.
- La cámara IP es accesible desde Home Assistant y conserva una dirección estable en la LAN.
- Los eventos quedan registrados con fecha/hora y se documenta el comportamiento ante pérdida de red o servidor.

Pruebas específicas: Separar detección, registro, accionamiento de sirena y visualización de cámara. Integrar vídeo mediante protocolo compatible de la cámara, no como imágenes MQTT. Probar falsas alarmas y pérdida de red.

Los casos detallados (normales, límites, fallos de comunicación, reinicio y recuperación) están precargados en [`pruebas/matriz-pruebas.md`](pruebas/matriz-pruebas.md).

## 7. Evidencias

Organizadas por hito del nodo en [`evidencias/`](evidencias/): fotografías del montaje real, mediciones, registros del monitor serie, capturas del broker y de Home Assistant. Convención de nombres: `AAAAMMDD_eq05_n05_hZ_descripcion.ext`.

## 8. Transferencia

Paquete en [`transferencia/`](transferencia/): instrucciones para replicar, problemas conocidos, preguntas frecuentes y actas de los equipos receptores. Protocolo: [`docs/05_protocolo_transferencia.md`](../../docs/05_protocolo_transferencia.md).

## 9. Criterios de aceptación

Lista verificable en [`criterios-aceptacion.md`](criterios-aceptacion.md). El nodo se declara terminado solo cuando todos los criterios están marcados con su evidencia y el instructor lo aprueba (tag `n05-v1.0`).

## Seguridad y límites

No accionar la sirena desde GPIO; usar etapa de potencia. Avisar antes de pruebas sonoras. Proteger las credenciales de la cámara y no exponer servicios a Internet. Considerar privacidad y consentimiento al captar vídeo. Normas generales: [`docs/03_normas_de_seguridad.md`](../../docs/03_normas_de_seguridad.md).
