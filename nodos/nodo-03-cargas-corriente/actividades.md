# Actividades · Nodo 3 · Control de cargas y medición de corriente

Procedimiento de referencia derivado de la guía oficial ([`docs/guias/03_Guia_Nodo3_Cargas_Corriente.pdf`](../../docs/guias/03_Guia_Nodo3_Cargas_Corriente.pdf)). Cada semana termina con una entrada en la bitácora y un push a la rama de trabajo.

## Reto

Resolver una necesidad concreta del entorno asignado usando este nodo. El equipo debe justificar sus decisiones, demostrar la función con evidencias y dejar un procedimiento que otro equipo pueda reproducir.

Resultado mínimo: función local segura, mensajes/estados documentados, integración con Mosquitto y Home Assistant, prueba de fallo y explicación individual.

## Objetivos específicos

- Controlar una o dos cargas de prueba usando salidas digitales y una interfaz de potencia compatible.
- Adquirir la señal del SCT013 con acondicionamiento y documentar calibración, límites e incertidumbre.
- Integrar estado de cargas y medida de corriente en Home Assistant sin confundir corriente, potencia y energía.

## Procedimiento semanal

### Semana 1 — Investigación y análisis de seguridad

Identificar el modelo exacto del SCT013: salida de corriente o tensión, rango y requisitos de carga. Investigar ADC, tensión máxima, polarización y protección del ESP32. Revisar la ficha del relé. Definir una carga de baja tensión y elaborar análisis de riesgo. No trabajar con conductores de red expuestos.

### Semana 2 — Montaje y pruebas locales

Validar el relé sin carga peligrosa. Diseñar y revisar con el instructor el acondicionamiento del SCT013 antes de conectar al ADC. Capturar lecturas en reposo y con carga conocida; comparar con instrumento de referencia.

### Semana 3 — Firmware y replicación

Implementar control de salidas, estado inicial seguro, lectura muestreada, cálculo de corriente eficaz y filtrado. Los receptores reproducen el circuito validado. Documentar frecuencia de muestreo, fórmula, calibración, desviación y límites.

### Semana 4 — MQTT e integración

Publicar estado de cada canal y corriente con unidades y frecuencia definida. No afirmar potencia activa o energía. Crear controles en Home Assistant y verificar que el estado publicado corresponde al estado de salida.

### Semana 5 — Adaptación y pruebas

Contextualizar: iluminación (vivienda, tienda), carga didáctica (restaurante), carga no crítica (hospital simulado), comparación de cargas (laboratorio). Probar conmutación repetida, reinicio, desconexión MQTT y lectura sin/con carga.

### Semana 6 — Entrega

Validar controles, mediciones y recuperación; incluir tabla comparativa, limitaciones metrológicas, esquema, firmware y guía de puesta en marcha.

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

- [ ] Análisis de riesgos y especificaciones de relé, SCT013 y acondicionamiento.
- [ ] Esquema eléctrico completo y tabla de pines.
- [ ] Código fuente y método de cálculo de la señal.
- [ ] Tabla de calibración/comparación con instrumento de referencia.
- [ ] Tópicos MQTT, unidades y entidades de Home Assistant.
- [ ] Matriz de pruebas y evidencia de control de carga segura.
- [ ] Manual de operación, límites de medición y recomendaciones de seguridad.
- [ ] Presentación institucional y banco de 30 preguntas con clave.

## Entregables de integración comunes

- [ ] Evidencia de integración de este nodo con el servidor Raspberry Pi 3 del equipo.
- [ ] Nombre del dispositivo, tópicos MQTT, formato de mensajes, unidades y política de disponibilidad documentados.
- [ ] Pruebas de comunicación normal, desconexión y recuperación.
- [ ] Descripción de cómo se adapta el nodo al entorno asignado y qué parámetros se modifican.
- [ ] Bitácora de cambios, problemas, soluciones y contribuciones de cada integrante.

## Cómo registrar el avance en GitHub

1. Cree un Issue «Tarea» por cada actividad de la semana con el milestone de la fase.
2. Trabaje en la rama `equipo-03/nodo-03-<tema>`.
3. Al terminar un hito del nodo, abra un PR con las evidencias en `evidencias/hito-N-*/` y actualice `criterios-aceptacion.md`.
4. Para H2 (nodo especialista) abra además un Issue «Entrega de hito».
