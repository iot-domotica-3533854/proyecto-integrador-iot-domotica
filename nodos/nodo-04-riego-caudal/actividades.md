# Actividades · Nodo 4 · Riego, humedad del suelo y caudal

Procedimiento de referencia derivado de la guía oficial ([`docs/guias/04_Guia_Nodo4_Riego.pdf`](../../docs/guias/04_Guia_Nodo4_Riego.pdf)). Cada semana termina con una entrada en la bitácora y un push a la rama de trabajo.

## Reto

Resolver una necesidad concreta del entorno asignado usando este nodo. El equipo debe justificar sus decisiones, demostrar la función con evidencias y dejar un procedimiento que otro equipo pueda reproducir.

Resultado mínimo: función local segura, mensajes/estados documentados, integración con Mosquitto y Home Assistant, prueba de fallo y explicación individual.

## Objetivos específicos

- Caracterizar y calibrar de forma orientativa el sensor de humedad del suelo para definir umbrales de riego.
- Accionar la electroválvula mediante una etapa de potencia segura y contabilizar el volumen con el caudalímetro.
- Implementar automatización con límites de tiempo y condiciones de parada, publicando variables y estados en Home Assistant.

## Procedimiento semanal

### Semana 1 — Investigación y diseño

Consultar especificaciones del higrómetro, YL-69, YF-S401 y electroválvula. Identificar tensión, corriente, señal, factor de pulsos y requisitos hidráulicos. Dibujar el circuito eléctrico y el esquema hidráulico. Definir recipiente de prueba, umbrales iniciales, duración máxima y estrategia de parada.

### Semana 2 — Pruebas locales por componente

Tomar lecturas del sensor en condiciones secas y húmedas reproducibles; documentar escala y límites. Comparar con YL-69 si está disponible. Contar pulsos del YF-S401. Probar la electroválvula con fuente de 12 V y etapa de potencia aprobada, con protección inductiva.

### Semana 3 — Control y replicación

Implementar máquina de estados con histéresis, tiempo máximo, contabilización de pulsos y cierre ante anomalía. Los receptores reproducen el montaje y registran la calibración de su propio sensor.

### Semana 4 — MQTT e integración

Publicar humedad, orden/estado de válvula, caudal estimado y volumen acumulado. Definir qué valores sobreviven a reinicio. Crear entidades y panel de riego en Home Assistant.

### Semana 5 — Adaptación y pruebas

Contextualizar al entorno. Probar suelo seco/húmedo, ausencia de flujo durante riego, tiempo máximo y pérdida de conexión. Asegurar cierre local seguro aunque el servidor no responda.

### Semana 6 — Entrega

Medir volumen con recipiente graduado como referencia; comparar con el estimado; documentar factor de pulsos y error. Validar automatización, protección, esquema, código y manual.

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

- [ ] Diagrama eléctrico e hidráulico y tabla de pines.
- [ ] Ficha de caracterización/calibración de humedad del suelo.
- [ ] Método de conversión de pulsos a volumen y tabla de comparación.
- [ ] Firmware con máquina de estados, histéresis y protecciones lógicas.
- [ ] Tópicos MQTT y entidades de Home Assistant.
- [ ] Matriz de pruebas de riego normal y anómalo.
- [ ] Manual de montaje, operación, mantenimiento y seguridad contra fugas.
- [ ] Presentación institucional y banco de 30 preguntas con clave.

## Entregables de integración comunes

- [ ] Evidencia de integración de este nodo con el servidor Raspberry Pi 3 del equipo.
- [ ] Nombre del dispositivo, tópicos MQTT, formato de mensajes, unidades y política de disponibilidad documentados.
- [ ] Pruebas de comunicación normal, desconexión y recuperación.
- [ ] Descripción de cómo se adapta el nodo al entorno asignado y qué parámetros se modifican.
- [ ] Bitácora de cambios, problemas, soluciones y contribuciones de cada integrante.

## Cómo registrar el avance en GitHub

1. Cree un Issue «Tarea» por cada actividad de la semana con el milestone de la fase.
2. Trabaje en la rama `equipo-04/nodo-04-<tema>`.
3. Al terminar un hito del nodo, abra un PR con las evidencias en `evidencias/hito-N-*/` y actualice `criterios-aceptacion.md`.
4. Para H2 (nodo especialista) abra además un Issue «Entrega de hito».
