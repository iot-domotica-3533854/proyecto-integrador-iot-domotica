# Nodo 3 · Control de cargas y medición de corriente

> Conmuta una o dos cargas de prueba de baja tensión mediante relé y mide la corriente con un SCT013 acondicionado, publicando estados y corriente RMS en Home Assistant.

| Dato | Valor |
|---|---|
| Equipo especialista inicial | `equipo-03` (confirmar en [`equipos/README.md`](../../equipos/README.md)) |
| Guía oficial | [`docs/guias/03_Guia_Nodo3_Cargas_Corriente.pdf`](../../docs/guias/03_Guia_Nodo3_Cargas_Corriente.pdf) |
| Nombre MQTT del nodo | `cargas` |
| Paquete Home Assistant | [`integracion/home-assistant/packages/nodo_cargas.yaml`](../../integracion/home-assistant/packages/nodo_cargas.yaml) |
| Estado del nodo | Diseño · Validación local · Comunicación · Integración · Transferido (actualizar) |
| Versión transferida | `n03-v?.?` (tag de Git; completar al aprobar H2) |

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

Los equipos receptores no modifican esta carpeta salvo para añadir su acta en `transferencia/actas/` y una fila en `transferencia/registro-transferencias.md`. Su réplica se documenta en `equipos/equipo-YY/replicas/nodo-03-cargas-corriente/`.

---

## 1. Propósito y alcance

Gestionar cargas del entorno (iluminación, carga didáctica representativa) con control remoto y verificación de estado, y estimar la corriente consumida para supervisión, sin confundir corriente con potencia o energía.

Fuera del alcance del prototipo: Medición de potencia activa o energía acumulada (solo se dispone de corriente); conmutación de cargas de red sin autorización y montaje protegido; uso como protección eléctrica.

Entorno asignado al equipo especialista: `vivienda | restaurante | tienda | hospital (simulación) | laboratorio` (completar) y adaptación prevista: _(completar)_.

## 2. Componentes y requisitos

| Elemento | Referencia | Consideraciones |
|---|---|---|
| Tarjeta | ESP32 | Verificar ADC: rango, atenuación y pines utilizables con Wi-Fi |
| Actuador | Módulo de relé de dos canales | Verificar tipo de entrada (nivel activo, optoacoplado) y capacidad de conmutación |
| Sensor | SCT013 (verificar variante exacta: salida de corriente o de tensión) | Requiere acondicionamiento y protección del ADC |
| Acondicionamiento | Resistencia de carga (si variante de corriente), divisor de polarización, condensador, protección | Revisado por el instructor antes de conectar |
| Carga de prueba | Carga segura de baja tensión | Toda prueba de red requiere autorización y supervisión |
| Instrumento | Multímetro o pinza amperimétrica de referencia | Para comparar lecturas |

Fuentes técnicas de referencia (registrar fecha de consulta):

- [YHDC SCT013 series datasheet](https://bc-robotics.com/datasheets/yhdc.pdf)
- [EAO Product Information Series 84 (cargas inductivas, diodo de rueda libre)](https://www.farnell.com/datasheets/1749134.pdf)
- [ESP32 Series Datasheet (Espressif)](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)

Inventario real utilizado (modelo exacto, cantidad, estado): ver [`hardware/lista-materiales.md`](hardware/lista-materiales.md).

## 3. Diseño

Decisiones que deben quedar justificadas con una fuente o una medición:

- Identificar la variante exacta del SCT013 y calcular el acondicionamiento correspondiente; documentar la fórmula.
- Polarizar la señal alterna dentro del rango del ADC y proteger la entrada.
- Definir frecuencia de muestreo, número de muestras y cálculo de corriente RMS; filtrado.
- Estado inicial seguro de los relés (desactivados) y tratamiento del nivel activo del módulo.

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

Convención: `<entorno>/cargas/<tipo>/<nombre>`. Contrato común: [`integracion/mqtt/contrato-topicos.md`](../../integracion/mqtt/contrato-topicos.md).

| Tipo | Tópico | Payload de ejemplo | Unidad | Frecuencia | Retain |
|---|---|---|---|---|---|
| Orden | `<entorno>/cargas/cmd/canal1` | ON / OFF | — | A demanda | No |
| Estado | `<entorno>/cargas/estado/canal1` | ON / OFF (estado aplicado por el firmware) | — | Al cambiar y al conectar | Sí |
| Orden | `<entorno>/cargas/cmd/canal2` | ON / OFF | — | A demanda | No |
| Estado | `<entorno>/cargas/estado/canal2` | ON / OFF | — | Al cambiar y al conectar | Sí |
| Telemetría | `<entorno>/cargas/tele/corriente` | `{"device":"cargas_01","variable":"corriente","value":0.42,"unit":"A","seq":31}` | A (RMS) | Cada N s | No |
| Disponibilidad | `<entorno>/cargas/disponibilidad` | online / offline (LWT) | — | Al conectar / desconectar | Sí |

Disponibilidad: el nodo se conecta con LWT `offline` (retenido) y publica `online` al conectar. Un dato retenido no garantiza que el sensor siga conectado: Home Assistant usa `availability_topic` y `expire_after` cuando aplica.

## 6. Pruebas

Pruebas mínimas de aceptación de la guía:

- La salida cambia de estado según la orden y mantiene comportamiento seguro al reiniciar.
- El SCT013 se conecta mediante circuito de acondicionamiento validado.
- La lectura cambia de forma coherente entre reposo y carga de prueba y se compara con referencia.
- Las unidades y limitaciones se muestran claramente en la interfaz.
- La solución no confunde corriente RMS con potencia activa ni energía acumulada.

Pruebas específicas: Identificar la variante exacta del SCT013 antes de diseñar el circuito. Comparar contra instrumento de referencia. Mostrar por separado orden del relé y corriente medida; no inferir potencia/energía solo desde corriente.

Los casos detallados (normales, límites, fallos de comunicación, reinicio y recuperación) están precargados en [`pruebas/matriz-pruebas.md`](pruebas/matriz-pruebas.md).

## 7. Evidencias

Organizadas por hito del nodo en [`evidencias/`](evidencias/): fotografías del montaje real, mediciones, registros del monitor serie, capturas del broker y de Home Assistant. Convención de nombres: `AAAAMMDD_eq03_n03_hZ_descripcion.ext`.

## 8. Transferencia

Paquete en [`transferencia/`](transferencia/): instrucciones para replicar, problemas conocidos, preguntas frecuentes y actas de los equipos receptores. Protocolo: [`docs/05_protocolo_transferencia.md`](../../docs/05_protocolo_transferencia.md).

## 9. Criterios de aceptación

Lista verificable en [`criterios-aceptacion.md`](criterios-aceptacion.md). El nodo se declara terminado solo cuando todos los criterios están marcados con su evidencia y el instructor lo aprueba (tag `n03-v1.0`).

## Seguridad y límites

No manipular conductores de red expuestos. La adquisición del SCT013 debe ser revisada por el instructor y contar con acondicionamiento y protección del ADC. Priorizar cargas de baja tensión. Normas generales: [`docs/03_normas_de_seguridad.md`](../../docs/03_normas_de_seguridad.md).
