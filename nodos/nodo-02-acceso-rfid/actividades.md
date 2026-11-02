# Actividades · Nodo 2 · Control de acceso RFID

Procedimiento de referencia derivado de la guía oficial ([`docs/guias/02_Guia_Nodo2_Acceso.pdf`](../../docs/guias/02_Guia_Nodo2_Acceso.pdf)). Cada semana termina con una entrada en la bitácora y un push a la rama de trabajo.

## Reto

Resolver una necesidad concreta del entorno asignado usando este nodo. El equipo debe justificar sus decisiones, demostrar la función con evidencias y dejar un procedimiento que otro equipo pueda reproducir.

Resultado mínimo: función local segura, mensajes/estados documentados, integración con Mosquitto y Home Assistant, prueba de fallo y explicación individual.

## Objetivos específicos

- Implementar la lectura RFID y distinguir identificadores de prueba autorizados y no autorizados.
- Diseñar una salida de apertura simulada con estado claramente diferenciado de la confirmación física de puerta.
- Registrar eventos y presentar estado e historial en Home Assistant de acuerdo con el entorno asignado.

## Procedimiento semanal

### Semana 1 — Investigación y diseño

Consultar la ficha del RC522 y de la tarjeta; confirmar SPI, pines, alimentación y niveles lógicos. Definir la lista de tags de prueba, regla de autorización, comportamiento ante tag desconocido y mecanismo de salida. Preparar esquema y máquina de estados.

### Semana 2 — Montaje y prueba local

Conectar el RC522 con el equipo apagado, revisando la tensión permitida por el módulo. Cargar un ejemplo de lectura, registrar los dos tags de prueba y comprobar lecturas repetidas. Implementar la decisión de autorización. Accionar únicamente un indicador o mecanismo de baja tensión.

### Semana 3 — Replicación y control robusto

Los equipos receptores replican el montaje. Implementar tiempo de desbloqueo, prevención de activaciones repetidas, registro de intentos y estado seguro al reiniciar. Si se usa OLED, mostrar mensajes sin revelar datos innecesarios. Documentar límites.

### Semana 4 — MQTT e integración

Publicar eventos, resultado de autorización y estado de la salida en tópicos separados. No publicar credenciales ni datos personales; los UID se tratan como identificadores técnicos. Crear entidades y registro de eventos en Home Assistant.

### Semana 5 — Adaptación y pruebas

Contextualizar: residentes simulados, zona restringida, bodega, recinto simulado, armario de equipos. Probar tag permitido, denegado, desconocido, lectura repetida, pérdida de red y reinicio. Añadir confirmación en la interfaz si se envía una orden remota.

### Semana 6 — Entrega

Validar todos los casos; documentar la lógica de autorización, esquema, firmware, mensajes MQTT y limitaciones de seguridad. Demostrar el nodo dentro del sistema de cinco nodos.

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

- [ ] Requisitos y diagrama de estados.
- [ ] Esquema SPI, tabla de pines y comprobaciones de alimentación.
- [ ] Firmware y lista de tags de prueba sin datos personales.
- [ ] Tabla de tópicos MQTT y eventos publicados.
- [ ] Matriz de pruebas, incluidos fallos y reinicios.
- [ ] Capturas de interfaz e historial en Home Assistant.
- [ ] Manual de montaje, configuración y limitaciones.
- [ ] Presentación institucional y banco de 30 preguntas con clave.

## Entregables de integración comunes

- [ ] Evidencia de integración de este nodo con el servidor Raspberry Pi 3 del equipo.
- [ ] Nombre del dispositivo, tópicos MQTT, formato de mensajes, unidades y política de disponibilidad documentados.
- [ ] Pruebas de comunicación normal, desconexión y recuperación.
- [ ] Descripción de cómo se adapta el nodo al entorno asignado y qué parámetros se modifican.
- [ ] Bitácora de cambios, problemas, soluciones y contribuciones de cada integrante.

## Cómo registrar el avance en GitHub

1. Cree un Issue «Tarea» por cada actividad de la semana con el milestone de la fase.
2. Trabaje en la rama `equipo-02/nodo-02-<tema>`.
3. Al terminar un hito del nodo, abra un PR con las evidencias en `evidencias/hito-N-*/` y actualice `criterios-aceptacion.md`.
4. Para H2 (nodo especialista) abra además un Issue «Entrega de hito».
