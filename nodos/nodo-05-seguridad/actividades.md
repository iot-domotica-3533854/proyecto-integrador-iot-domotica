# Actividades · Nodo 5 · Seguridad, cámara IP y alarma

Procedimiento de referencia derivado de la guía oficial ([`docs/guias/05_Guia_Nodo5_Seguridad.pdf`](../../docs/guias/05_Guia_Nodo5_Seguridad.pdf)). Cada semana termina con una entrada en la bitácora y un push a la rama de trabajo.

## Reto

Resolver una necesidad concreta del entorno asignado usando este nodo. El equipo debe justificar sus decisiones, demostrar la función con evidencias y dejar un procedimiento que otro equipo pueda reproducir.

Resultado mínimo: función local segura, mensajes/estados documentados, integración con Mosquitto y Home Assistant, prueba de fallo y explicación individual.

## Objetivos específicos

- Detectar movimiento con PIR y generar eventos temporizados con estados armado, desarmado y alarma.
- Accionar una sirena de 12 V mediante interfaz de potencia y protección adecuadas.
- Integrar la cámara IP, registrar eventos y generar avisos/reportes acordes al entorno asignado.

## Procedimiento semanal

### Semana 1 — Investigación y diseño

Consultar ficha del PIR, relé y sirena; revisar corriente, tensión y aislamiento. Identificar el protocolo de la cámara IP y los requisitos de visualización. Reservar IP por MAC en el router. Diseñar estados, temporizadores, zona de detección, política de armado/desarmado y manejo de falsas alarmas.

### Semana 2 — Prueba local de detección y alarma

Conectar el PIR y verificar estabilización, detección y tiempo de retención. Probar la salida con un indicador antes de conectar la sirena. Accionar la sirena mediante relé o etapa adecuada y fuente dimensionada. Integrar la cámara en la red y comprobar la visualización desde un cliente.

### Semana 3 — Replicación y eventos

Los receptores replican el montaje. Implementar armado/desarmado, ventana de entrada/salida si aplica, duración máxima de sirena, registro de eventos y prevención de alarmas repetitivas. ESP32-CAM solo como extensión.

### Semana 4 — MQTT, cámara y servidor

Publicar movimiento, modo, alarma y disponibilidad. Integrar la cámara con la integración compatible en Home Assistant. No enviar vídeo por MQTT. Verificar que IP reservada, credenciales y visualización se mantengan tras reinicio.

### Semana 5 — Adaptación y pruebas

Contextualizar al entorno. Probar movimiento, armado/desarmado, desconexión de cámara, pérdida de Wi-Fi, pérdida del servidor y recuperación. Definir comportamiento local sin servidor.

### Semana 6 — Reporte y entrega

Generar un reporte con fecha/hora, tipo de evento, modo y resultado de la alarma. Verificar notificaciones, historial y acceso a vídeo. Documentar falsas alarmas, límites del PIR y condiciones de prueba.

## Hitos del nodo y condición de avance

### Hito 1 — Comprender y diseñar

Definir requisito, revisar fichas, escoger tarjeta y elaborar diagrama y tabla de conexiones.

Condición de avance: Diseño justificado y revisión de seguridad aprobada.

Evidencias en `evidencias/hito-1-diseno/`.

### Hito 2 — Validar localmente

Probar componentes por separado; luego ejecutar la función integrada y registrar datos.

Condición de avance: Código o lógica funcional, mediciones y pruebas unitarias.

Evidencias en `evidencias/hito-2-validacion-local/`.

### Hito 3 — Comunicar

Definir tópicos, payloads, unidades, estados, disponibilidad y reconexión.

Condición de avance: Mensajes observables en el broker y prueba de desconexión/recuperación.

Evidencias en `evidencias/hito-3-comunicacion/`.

### Hito 4 — Integrar y contextualizar

Crear entidades, panel y automatizaciones ajustadas al entorno.

Condición de avance: Demostración desde entrada/medición hasta interfaz/actuador.

Evidencias en `evidencias/hito-4-integracion/`.

### Hito 5 — Verificar y transferir

Ejecutar pruebas normales y de fallo, documentar correcciones y entregar a otro equipo.

Condición de avance: Matriz con resultados, manual reproducible y explicación individual.

Evidencias en `evidencias/hito-5-verificacion-transferencia/`.

## Preguntas orientadoras

- ¿Qué necesidad concreta del entorno se atiende y qué comportamiento demostraría que se resolvió?
- ¿Qué ficha técnica respalda la selección del componente, pin, tensión, bus o protocolo?
- ¿Qué variable se mide o qué acción se ordena, en qué unidad y con qué limitaciones?
- ¿Cómo se distingue una orden enviada de un estado realmente observado?
- ¿Qué ocurre ante sensor desconectado, pérdida de Wi-Fi/MQTT o reinicio?
- ¿Qué evidencia permitiría a otro equipo reproducir y explicar el resultado?

## Entregables específicos

- [ ] Diagrama de arquitectura de seguridad y esquema eléctrico.
- [ ] Tabla de pines, fuente y especificación de la etapa de sirena.
- [ ] Firmware con estados, temporizadores y condiciones de alarma.
- [ ] Configuración de cámara sin publicar credenciales y reserva DHCP documentada.
- [ ] Tópicos MQTT, automatizaciones y capturas de historial/panel.
- [ ] Matriz de pruebas, incluyendo pérdida de cámara y servidor.
- [ ] Ejemplo de reporte de anomalías y manual de operación.
- [ ] Presentación institucional y banco de 30 preguntas con clave.

## Entregables de integración comunes

- [ ] Evidencia de integración de este nodo con el servidor Raspberry Pi 3 del equipo.
- [ ] Nombre del dispositivo, tópicos MQTT, formato de mensajes, unidades y política de disponibilidad documentados.
- [ ] Pruebas de comunicación normal, desconexión y recuperación.
- [ ] Descripción de cómo se adapta el nodo al entorno asignado y qué parámetros se modifican.
- [ ] Bitácora de cambios, problemas, soluciones y contribuciones de cada integrante.

## Cómo registrar el avance en GitHub

1. Cree un Issue «Tarea» por cada actividad de la semana con el milestone de la fase.
2. Trabaje en la rama `equipo-05/nodo-05-<tema>`.
3. Al terminar un hito del nodo, abra un PR con las evidencias en `evidencias/hito-N-*/` y actualice `criterios-aceptacion.md`.
4. Para H2 (nodo especialista) abra además un Issue «Entrega de hito».
