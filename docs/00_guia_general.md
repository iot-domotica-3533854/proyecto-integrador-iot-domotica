# Guía general del proyecto

Resumen operativo de la guía general revisada. El documento oficial completo está en [`guias/00_Guia_General_Domotica.pdf`](guias/00_Guia_General_Domotica.pdf).

## 1. Reto

Un establecimiento necesita supervisar variables ambientales, controlar un acceso, gestionar cargas eléctricas, automatizar el riego y detectar eventos de seguridad. Cada equipo construirá un prototipo educativo que permita supervisar y controlar estas funciones desde una interfaz común, comunicarse por la red local, registrar eventos y recuperarse de fallos básicos. La solución deberá funcionar en condiciones de prueba y quedar documentada para que otro equipo pueda reproducirla.

La estrategia es progresiva: cada equipo se especializa inicialmente en un nodo, documenta y transfiere lo aprendido y después implementa los cuatro nodos restantes. El producto final no es el nodo especialista: es el sistema contextualizado, integrado, probado y reproducible.

## 2. Criterios de aceptación comunes

| ID | Criterio verificable | Evidencia mínima | Dónde se guarda |
|---|---|---|---|
| A1 | Los cinco nodos realizan su función mínima local y sus estados se pueden observar. | Demostración y registro de prueba por nodo. | `equipos/equipo-XX/replicas/*/` y `nodos/*/pruebas/` |
| A2 | Los nodos publican telemetría, estados o eventos con nombres y formato documentados; las órdenes se reconocen. | Mapa de tópicos, ejemplos de mensajes y captura/log de MQTT. | `equipos/equipo-XX/fase-4-servidor-integracion/` |
| A3 | Home Assistant muestra entidades de los cinco nodos y un panel coherente con el entorno. | Capturas del panel y lista de entidades. | `equipos/equipo-XX/fase-4-*` y `fase-5-*` |
| A4 | Se ejecutan pruebas normales, de dato inválido, desconexión y recuperación. | Matriz de pruebas con resultado esperado/obtenido y corrección. | `equipos/equipo-XX/fase-5-contextualizacion-pruebas/` |
| A5 | Otro equipo reproduce al menos un procedimiento de nodo usando la documentación. | Acta de transferencia y observaciones del receptor. | `nodos/*/transferencia/actas/` |
| A6 | Cada integrante explica la arquitectura, una decisión técnica, una prueba y una medida de seguridad. | Preguntas individuales o demostración registrada. | `equipos/equipo-XX/fase-6-validacion-entrega/reflexiones-individuales/` |

No se exige que el prototipo alcance prestaciones de un producto comercial o certificado. Los límites, tolerancias y umbrales deben quedar declarados y justificados; no se deben inventar resultados ni presentar capturas ajenas como evidencia propia.

## 3. Objetivo general

Diseñar, implementar, integrar y documentar una solución domótica educativa con cinco nodos embebidos y un servidor propio en Raspberry Pi 3, adaptada a un entorno asignado, mediante investigación técnica, experimentación, transferencia entre pares y validación funcional reproducible.

## 4. Objetivos específicos (desempeños observables)

- Consultar fichas técnicas y documentación oficial para justificar la selección de tarjetas, sensores, actuadores, alimentación, buses y bibliotecas.
- Construir y validar un nodo especialista con pruebas locales, registro de mediciones, fallos y soluciones.
- Transferir el conocimiento mediante demostración y documentación que permita a otro equipo reproducir el procedimiento.
- Implementar los cuatro nodos restantes en una versión mínima funcional y adaptar reglas, umbrales, alertas y paneles al entorno.
- Configurar Raspberry Pi 3 con Docker, Mosquitto y Home Assistant; documentar tópicos, mensajes, entidades, disponibilidad y cámara.
- Ejecutar pruebas unitarias, de integración, de desconexión y de recuperación; analizar discrepancias entre resultados esperados y observados.
- Demostrar individualmente decisiones de diseño, diagnóstico y prácticas de seguridad.

## 5. Entornos y enfoque funcional

| Entorno | Necesidad y enfoque sugerido | Límite o consideración |
|---|---|---|
| Vivienda | Confort; iluminación; acceso de residentes; riego; alarmas por horario. | No presentar el prototipo como sistema certificado de seguridad. |
| Restaurante | Almacenamiento simulado; zona restringida; supervisión de cargas; alertas fuera de horario. | Evitar intervenir equipos reales del establecimiento. |
| Tienda | Acceso a bodega; iluminación; consumo; detección en horario de cierre. | Usar cargas de prueba seguras y datos simulados. |
| Hospital (simulación) | Zona simulada; recinto restringido; trazabilidad y priorización de avisos. | No usar para decisiones clínicas ni instalar en áreas reales de atención. |
| Laboratorio de electrónica | Trazabilidad de pruebas; control de área; medición; diagnóstico y reproducibilidad. | Asegurar condiciones de ensayo, registro y desconexión segura. |

Cada equipo elabora una ficha de contexto (plantilla: [`plantillas/plantilla-ficha-entorno.md`](../plantillas/plantilla-ficha-entorno.md)).

## 6. Roles

| Rol | Responsabilidades principales |
|---|---|
| Coordinación | Organiza tareas, tiempos, reuniones, inventario, acuerdos y seguimiento de hitos. Administra los Issues del equipo. |
| Hardware y seguridad | Consulta fichas técnicas; justifica conexiones, alimentación, protección y montaje seguro. |
| Firmware e integración | Desarrolla y versiona código; configura conectividad, MQTT, entidades y dependencias. |
| Pruebas y documentación | Define casos de prueba, registra evidencias, mantiene la bitácora y prepara manuales. |
| Todos los integrantes | Participan en investigación, montaje, revisión de código, pruebas y socialización; pueden explicar el sistema completo. |
| Equipo especialista inicial | Entrega guía reproducible, código, esquemas, resultados, errores frecuentes y recomendaciones. |
| Instructor | Facilita recursos, valida condiciones de riesgo, orienta demostraciones y aprueba criterios de aceptación. |

Los roles rotan durante el proyecto. Registre el responsable y la contribución por tarea en la bitácora y en los Issues (campo «Assignees»).

## 7. Fases, hitos y entregables mínimos

| Fase | Trabajo principal | Hito de aprobación y evidencia |
|---|---|---|
| 1. Inicio y especialización | Asignar entorno y nodo; revisar inventario; definir necesidad, arquitectura, riesgos y plan de pruebas; validar componentes por separado. | H1: ficha del entorno, roles, inventario, diagrama de bloques, fuentes técnicas y riesgos identificados. |
| 2. Nodo especialista | Completar firmware y montaje; validar función local; preparar esquema, tabla de pines, código y guía reproducible. | H2: el nodo especialista supera las pruebas acordadas; al menos un caso normal y uno anómalo. |
| 3. Transferencia y replicación | Presentar el nodo; los receptores reproducen el procedimiento y anotan adaptaciones; implementar los cuatro nodos restantes en versión mínima. | H3: registro de transferencia validado por el receptor; cinco nodos con prueba local básica. |
| 4. Servidor e integración | Configurar Docker, Mosquitto y Home Assistant; acordar tópicos y mensajes; integrar los nodos y la cámara. | H4: servidor accesible en red local; mensajes MQTT y entidades de los cinco nodos; configuración sin secretos. |
| 5. Contextualización y pruebas | Crear panel y automatizaciones por entorno; probar anomalías, desconexión y recuperación; corregir defectos. | H5: matriz de pruebas ejecutada, fallos y correcciones registrados; panel y reglas demostrables. |
| 6. Validación y entrega | Pruebas de aceptación; revisión entre pares; manual, respaldos, presentación y evaluación individual. | H6: lista de aceptación completa, expediente técnico reproducible y explicación individual. |

Regla de avance: si un hito no se cumple, registre qué falla, su causa probable, la acción correctiva, el responsable y la fecha de nueva prueba (Issue de tipo «Incidencia»). El instructor puede autorizar avanzar con una limitación explícita, pero no marcar como aprobado algo que no se ha probado.

## 8. Entregables finales

- Ficha del entorno y requisitos.
- Diagrama general de arquitectura, diagramas de conexión, tabla de pines, alimentación, lista de materiales y referencias técnicas.
- Cinco nodos funcionales con firmware versionado, dependencias, procedimiento de puesta en marcha y prueba local.
- Configuración reproducible de Raspberry Pi 3, Docker, Mosquitto y Home Assistant, sin secretos.
- Mapa de tópicos MQTT, estructura de mensajes, unidades, estados, eventos, disponibilidad y entidades.
- Panel móvil, automatizaciones y descripción de su adaptación al entorno.
- Matriz de pruebas unitarias e integrales, mediciones, fallos, correcciones, desconexión y recuperación.
- Bitácora incremental, manual de instalación y puesta en marcha, problemas frecuentes y respaldos sin credenciales.
- Paquete de transferencia del nodo especialista y registro de reproducción por otro equipo.
- Presentación final y banco de 30 preguntas de selección múltiple (cuatro opciones, una correcta) con tabla de respuestas.
- Reflexión individual.

## 9. Criterio de culminación

El proyecto se considera culminado cuando los cinco nodos cumplen las funciones mínimas acordadas; están integrados al servidor del equipo; la interfaz y las automatizaciones corresponden al entorno asignado; se han ejecutado y registrado las pruebas de aceptación; se documentaron fallos y límites; otro equipo logró reproducir una prueba del nodo especialista; y cada integrante demuestra comprensión individual.
