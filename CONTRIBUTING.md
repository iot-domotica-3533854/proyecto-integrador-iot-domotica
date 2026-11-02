# Guía de contribución

Este documento explica cómo aportar cambios al repositorio sin sobrescribir el trabajo de otros equipos y manteniendo la trazabilidad que exige la evaluación.

## Reglas básicas

1. Nadie trabaja directamente sobre `main`. Todo cambio entra por Pull Request (PR).
2. Una rama por cambio significativo. Nombre: `equipo-XX/<ambito>-<descripcion-corta>`.
   - Ejemplos: `equipo-01/nodo-01-lectura-dht11`, `equipo-03/servidor-mosquitto`, `equipo-02/replica-nodo-04`.
3. Cada equipo modifica solo:
   - Su carpeta `equipos/equipo-XX/`.
   - La carpeta del nodo en el que es especialista (`nodos/nodo-XX-*/`).
   - Registros de transferencia de otros nodos cuando actúa como receptor (solo añadir filas o actas).
4. Los cambios en `docs/`, `integracion/` (configuración común), `plantillas/`, `.github/` o en el contrato MQTT requieren revisión del instructor.
5. Ningún commit puede contener contraseñas, claves Wi-Fi, tokens, credenciales MQTT o de cámaras. Use los archivos `*.example.*` y mantenga las copias reales fuera del control de versiones.

## Mensajes de commit

Formato recomendado (inspirado en Conventional Commits):

```
<tipo>(<ambito>): <descripcion en presente y en minúsculas>
```

| Tipo | Uso |
|---|---|
| `feat` | Nueva funcionalidad de firmware o configuración |
| `fix` | Corrección de un defecto |
| `docs` | Documentación, README, manuales |
| `test` | Casos de prueba, matrices, resultados |
| `evid` | Evidencias (fotos, capturas, registros) |
| `hw` | Esquemas, tabla de pines, lista de materiales |
| `conf` | Configuración de Docker, Mosquitto o Home Assistant |
| `chore` | Mantenimiento, orden de archivos |

Ejemplos:

```
feat(nodo-02): decision de autorizacion con lista de tags de prueba
test(nodo-04): matriz de riego con caso de ausencia de flujo
evid(equipo-03): capturas H4 de entidades en Home Assistant
```

## Pull Requests

- Use la plantilla que aparece al abrir el PR; complete todas las casillas que apliquen.
- Enlace el Issue: `Closes #12`.
- Incluya o enlace las evidencias (rutas dentro del repositorio).
- Indique cómo se probó el cambio y qué resultado se obtuvo.
- La verificación automática debe pasar (secretos, archivos pesados, estructura).
- Al menos una revisión aprobada antes de integrar (instructor o equipo par designado).

## Issues

Use los formularios disponibles en la pestaña Issues:

- Tarea: trabajo planificado de una fase.
- Incidencia: fallo de hardware, firmware, red o integración, con diagnóstico.
- Entrega de hito: solicitud de revisión de un hito H1–H6.
- Transferencia: registro de una sesión de transferencia entre equipos.

Etiquete por tipo (`hardware`, `firmware`, `mqtt`, `integracion`, `evidencia`, `bloqueo`…), equipo y nodo, y asocie el hito (milestone) de la fase.

## Evidencias y archivos binarios

- Imágenes en JPG/PNG, ancho máximo recomendado 1600 px, menos de 2 MB.
- Vídeos: máximo 30 s y 10 MB; si superan el límite, súbalos a un servicio institucional y deje el enlace en el README de la evidencia.
- Registros serie y de broker en `.txt` o `.log`.
- Nombre: `AAAAMMDD_eqXX_nYY_hZ_descripcion.ext` (ver `plantillas/plantilla-evidencias.md`).

## Verificación local antes de subir

```bash
python3 scripts/verificar_repositorio.py
```
