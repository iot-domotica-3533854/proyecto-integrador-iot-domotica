# Nodo 2 · Control de acceso RFID

> Lee tags RFID con un RC522, decide la autorización según una lista de tags de prueba, activa una salida de apertura simulada de baja tensión y registra los eventos en Home Assistant.

| Dato | Valor |
|---|---|
| Equipo especialista inicial | `equipo-02` (confirmar en [`equipos/README.md`](../../equipos/README.md)) |
| Guía oficial | [`docs/guias/02_Guia_Nodo2_Acceso.pdf`](../../docs/guias/02_Guia_Nodo2_Acceso.pdf) |
| Nombre MQTT del nodo | `acceso` |
| Paquete Home Assistant | [`integracion/home-assistant/packages/nodo_acceso.yaml`](../../integracion/home-assistant/packages/nodo_acceso.yaml) |
| Estado del nodo | Diseño · Validación local · Comunicación · Integración · Transferido (actualizar) |
| Versión transferida | `n02-v?.?` (tag de Git; completar al aprobar H2) |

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

Los equipos receptores no modifican esta carpeta salvo para añadir su acta en `transferencia/actas/` y una fila en `transferencia/registro-transferencias.md`. Su réplica se documenta en `equipos/equipo-YY/replicas/nodo-02-acceso-rfid/`.

---

## 1. Propósito y alcance

Controlar el acceso a una zona del entorno asignado (residentes, zona restringida, bodega, recinto simulado, armario de equipos) diferenciando lectura, decisión de autorización, orden de salida y confirmación física, con registro de intentos.

Fuera del alcance del prototipo: Cerraduras conectadas a red eléctrica; seguridad criptográfica (el UID no es una credencial robusta); gestión de usuarios reales o datos personales.

Entorno asignado al equipo especialista: `vivienda | restaurante | tienda | hospital (simulación) | laboratorio` (completar) y adaptación prevista: _(completar)_.

## 2. Componentes y requisitos

| Elemento | Referencia | Consideraciones |
|---|---|---|
| Tarjeta | ESP32 compatible con SPI | Verificar pines SPI de la tarjeta |
| Lector RFID | Módulo RC522 (NXP MFRC522) | Verificar tensión de alimentación admitida por el módulo |
| Tags | Dos tags de prueba (y uno no autorizado para pruebas) | Usar alias, sin datos personales |
| Salida | Relé de dos canales o indicador LED/zumbador de baja tensión | Sin cerraduras de red |
| Opcional | OLED 0,96 in; sensor de puerta (contacto magnético) para confirmación física |  |

Fuentes técnicas de referencia (registrar fecha de consulta):

- [MFRC522 Contactless reader IC datasheet Rev. 3.9 (NXP)](https://media.digikey.com/pdf/Data%20Sheets/NXP%20PDFs/MFRC522.pdf)
- [ESP32 Series Datasheet (Espressif)](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)

Inventario real utilizado (modelo exacto, cantidad, estado): ver [`hardware/lista-materiales.md`](hardware/lista-materiales.md).

## 3. Diseño

Decisiones que deben quedar justificadas con una fuente o una medición:

- Máquina de estados: reposo, lectura, autorizado, denegado y fallo.
- Regla de autorización y lista de tags de prueba (alias); comportamiento ante tag desconocido.
- Tiempo de desbloqueo, prevención de activaciones repetidas y estado seguro (cerrado) al reiniciar.
- Separar orden de salida y confirmación física de puerta (si se dispone de sensor de contacto).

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

Convención: `<entorno>/acceso/<tipo>/<nombre>`. Contrato común: [`integracion/mqtt/contrato-topicos.md`](../../integracion/mqtt/contrato-topicos.md).

| Tipo | Tópico | Payload de ejemplo | Unidad | Frecuencia | Retain |
|---|---|---|---|---|---|
| Evento | `<entorno>/acceso/evento/lectura` | `{"device":"acceso_01","tag":"tag_prueba_A","resultado":"autorizado","seq":7}` | — | Al leer | No |
| Estado | `<entorno>/acceso/estado/salida` | ACTIVA / INACTIVA | — | Al cambiar | Sí |
| Estado | `<entorno>/acceso/estado/puerta` | ABIERTA / CERRADA (solo si hay sensor físico) | — | Al cambiar | Sí |
| Orden | `<entorno>/acceso/cmd/salida` | ABRIR (apertura remota con confirmación en HA) | — | A demanda | No |
| Disponibilidad | `<entorno>/acceso/disponibilidad` | online / offline (LWT) | — | Al conectar / desconectar | Sí |

Disponibilidad: el nodo se conecta con LWT `offline` (retenido) y publica `online` al conectar. Un dato retenido no garantiza que el sensor siga conectado: Home Assistant usa `availability_topic` y `expire_after` cuando aplica.

## 6. Pruebas

Pruebas mínimas de aceptación de la guía:

- Se reconocen ambos tags de prueba de forma consistente.
- El tag autorizado activa la salida durante el tiempo previsto y el no autorizado no la activa.
- Los eventos autorizados y denegados aparecen en el registro.
- El estado de salida se distingue de una confirmación física de apertura.
- La pérdida de red no genera apertura no autorizada; el comportamiento queda documentado.

Pruebas específicas: Separar lectura, decisión de autorización, orden de salida y confirmación física. Probar dos tags de ensayo, tag desconocido, lector fallido y pérdida de red. El UID no es credencial criptográfica robusta.

Los casos detallados (normales, límites, fallos de comunicación, reinicio y recuperación) están precargados en [`pruebas/matriz-pruebas.md`](pruebas/matriz-pruebas.md).

## 7. Evidencias

Organizadas por hito del nodo en [`evidencias/`](evidencias/): fotografías del montaje real, mediciones, registros del monitor serie, capturas del broker y de Home Assistant. Convención de nombres: `AAAAMMDD_eq02_n02_hZ_descripcion.ext`.

## 8. Transferencia

Paquete en [`transferencia/`](transferencia/): instrucciones para replicar, problemas conocidos, preguntas frecuentes y actas de los equipos receptores. Protocolo: [`docs/05_protocolo_transferencia.md`](../../docs/05_protocolo_transferencia.md).

## 9. Criterios de aceptación

Lista verificable en [`criterios-aceptacion.md`](criterios-aceptacion.md). El nodo se declara terminado solo cuando todos los criterios están marcados con su evidencia y el instructor lo aprueba (tag `n02-v1.0`).

## Seguridad y límites

Los UID RFID no son una credencial criptográfica robusta; usar solo tags de prueba. La salida debe ser de baja tensión y no debe confundirse con confirmación física de puerta. Normas generales: [`docs/03_normas_de_seguridad.md`](../../docs/03_normas_de_seguridad.md).
