# Actividades · Nodo 1 · Medición de variables ambientales

Procedimiento de referencia derivado de la guía oficial ([`docs/guias/01_Guia_Nodo1_Ambiental.pdf`](../../docs/guias/01_Guia_Nodo1_Ambiental.pdf)). Cada semana termina con una entrada en la bitácora y un push a la rama de trabajo.

## Reto

Resolver una necesidad concreta del entorno asignado usando este nodo. El equipo debe justificar sus decisiones, demostrar la función con evidencias y dejar un procedimiento que otro equipo pueda reproducir.

Resultado mínimo: función local segura, mensajes/estados documentados, integración con Mosquitto y Home Assistant, prueba de fallo y explicación individual.

## Objetivos específicos

- Conectar y programar DHT11 y TSL2591 verificando alimentación, buses, pines y compatibilidad de librerías.
- Publicar temperatura, humedad e iluminación mediante MQTT e integrarlas en Home Assistant.
- Validar lecturas, manejo de errores, disponibilidad y adaptación de umbrales al entorno asignado.

## Procedimiento semanal

### Semana 1 — Investigación y diseño

Consultar fichas técnicas de la tarjeta, DHT11 y TSL2591; identificar tensión de alimentación, pines, bus de comunicación, librerías y restricciones de GPIO. Dibujar diagrama de bloques y esquema de conexiones. Definir intervalo de muestreo, unidades, rangos plausibles y criterios de lectura inválida.

### Semana 2 — Montaje y validación local

Con el circuito desenergizado, cablear según las fichas técnicas; comprobar conexiones y alimentar de forma controlada. Probar primero el DHT11 y después el TSL2591; finalmente integrar ambos. Mostrar resultados por monitor serie; registrar valores, condiciones ambientales, errores y ajustes. Preparar la demostración.

### Semana 3 — Replicación y firmware robusto

Los equipos receptores construyen su versión con la documentación transferida. Implementar lecturas periódicas, número de secuencia, validación de valores, tratamiento de fallo del sensor y reconexión Wi-Fi. Comparar al menos dos lecturas o condiciones ambientales.

### Semana 4 — MQTT y Home Assistant

Definir tópicos por entorno y dispositivo. Publicar mensajes con unidades y nombres claros; comprobar con un cliente MQTT. Configurar entidades en Home Assistant y revisar disponibilidad.

### Semana 5 — Adaptación y pruebas

Crear panel ambiental y automatizaciones acordes al escenario (confort en vivienda, seguimiento de zona en restaurante, supervisión de tienda, zona simulada de hospital, laboratorio). Probar lectura normal, sensor desconectado, pérdida de Wi-Fi y recuperación. No presentar los sensores como instrumentos certificados.

### Semana 6 — Entrega

Ejecutar pruebas de aceptación, depurar código, respaldar firmware y configuración, completar manual y preparar la demostración integrada de los cinco nodos.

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

- [ ] Ficha de requisitos y diagrama de bloques.
- [ ] Esquema eléctrico y tabla de pines.
- [ ] Lista de materiales, librerías y versiones.
- [ ] Código fuente comentado e instrucciones de compilación/carga.
- [ ] Tabla de tópicos MQTT y ejemplos de mensajes con unidades.
- [ ] Matriz de pruebas con valores observados y evidencias.
- [ ] Capturas de entidades y panel de Home Assistant.
- [ ] Manual breve de montaje, calibración orientativa y diagnóstico.
- [ ] Presentación institucional y banco de 30 preguntas con clave.

## Entregables de integración comunes

- [ ] Evidencia de integración de este nodo con el servidor Raspberry Pi 3 del equipo.
- [ ] Nombre del dispositivo, tópicos MQTT, formato de mensajes, unidades y política de disponibilidad documentados.
- [ ] Pruebas de comunicación normal, desconexión y recuperación.
- [ ] Descripción de cómo se adapta el nodo al entorno asignado y qué parámetros se modifican.
- [ ] Bitácora de cambios, problemas, soluciones y contribuciones de cada integrante.

## Cómo registrar el avance en GitHub

1. Cree un Issue «Tarea» por cada actividad de la semana con el milestone de la fase.
2. Trabaje en la rama `equipo-01/nodo-01-<tema>`.
3. Al terminar un hito del nodo, abra un PR con las evidencias en `evidencias/hito-N-*/` y actualice `criterios-aceptacion.md`.
4. Para H2 (nodo especialista) abra además un Issue «Entrega de hito».
