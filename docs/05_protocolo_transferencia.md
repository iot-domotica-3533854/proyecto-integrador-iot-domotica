# Protocolo de transferencia de conocimiento

La transferencia es el mecanismo por el cual el equipo especialista entrega su nodo a los demás equipos de forma que puedan reproducirlo sin depender de instrucciones orales.

## Flujo

```mermaid
sequenceDiagram
  participant E as Equipo especialista
  participant R as Equipo receptor
  participant I as Instructor
  E->>E: Completa paquete de transferencia (transferencia/README.md)
  E->>I: Issue "Entrega de hito" H2 aprobado
  E->>R: Presentación de 30 min (18 + 7 + 5)
  R->>R: Reproduce la prueba clave solo con la documentación
  R->>E: Registra dudas, diferencias y adaptaciones
  R->>R: Acta en nodos/nodo-XX/transferencia/actas/
  R->>I: Issue "Transferencia" con resultado
  I->>I: Valida (H3) si hay evidencia de reproducción
```

## Paquete mínimo del equipo especialista

Ubicación: `nodos/nodo-XX-*/transferencia/`.

- Diagrama de bloques, esquema eléctrico y tabla de pines.
- Lista de materiales con referencias exactas.
- Código versionado (etiqueta de versión o hash de commit) e instrucciones de compilación y carga.
- Tópicos y ejemplos de mensajes MQTT.
- Pruebas ejecutadas con resultados, errores frecuentes y soluciones verificadas.
- Límites conocidos y adaptaciones permitidas.
- Preguntas frecuentes (`faq.md`).

## Sesión de transferencia

| Bloque | Duración | Contenido |
|---|---|---|
| Exposición | 18 min | Contexto, requisitos, componentes, esquema, procedimiento, lógica del firmware, pruebas, integración, fallas y recomendaciones |
| Demostración o análisis técnico | 7 min | Funcionamiento real y una prueba en vivo |
| Preguntas | 5 min | Todos los integrantes responden |

Use la plantilla institucional de presentación, diagramas propios y fotografías del montaje real.

## Responsabilidades del equipo receptor

1. Reproducir una prueba clave sin depender de instrucciones orales del especialista.
2. Explicar qué comprueba esa prueba.
3. Registrar dudas, diferencias de hardware y adaptaciones (por ejemplo, cambio de tarjeta o de pines).
4. Crear el acta con [`plantillas/plantilla-transferencia.md`](../plantillas/plantilla-transferencia.md) y abrir el Issue «Transferencia».
5. Documentar su réplica en `equipos/equipo-YY/replicas/nodo-XX-*/`.

## Criterio de validación

La transferencia se considera validada cuando existe evidencia de que el receptor reprodujo y explicó la función esencial. Si no se logra, el especialista corrige la documentación (PR) y se programa una nueva sesión. Las correcciones a la documentación derivadas de la transferencia son una evidencia positiva de mejora.
