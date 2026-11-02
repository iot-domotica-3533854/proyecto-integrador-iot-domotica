# Paquete de transferencia · Nodo 3 · Control de cargas y medición de corriente

Propósito: que un equipo receptor reproduzca el nodo y su prueba clave usando solo esta documentación.

## Contenido del paquete (lista del especialista)

- [ ] Diagrama de bloques, esquema y tabla de pines (`../hardware/`).
- [ ] Lista de materiales con referencias exactas.
- [ ] Versión del firmware a reproducir: tag `n03-v?.?` o commit `_______`.
- [ ] Instrucciones de compilación y carga (`../firmware/README.md`).
- [ ] Tópicos y ejemplos de mensajes MQTT (README, sección 5).
- [ ] Pruebas ejecutadas con resultados (`../pruebas/matriz-pruebas.md`).
- [ ] Errores frecuentes y soluciones verificadas ([`faq.md`](faq.md)).
- [ ] Límites conocidos y adaptaciones permitidas (abajo).
- [ ] Presentación de transferencia (enlace o PDF en `presentacion/`).

## Guía rápida de réplica

1. Revise la lista de materiales y confirme que dispone de los mismos modelos; anote diferencias.
2. Monte el circuito desenergizado según el esquema y la tabla de pines.
3. Compile la versión indicada (`git switch --detach n03-v?.?` para inspeccionarla).
4. Ejecute la prueba clave: _(el especialista indica aquí el ID de la prueba, p. ej. P02)_.
5. Registre el resultado en su acta y en `equipos/equipo-YY/replicas/nodo-03-cargas-corriente/`.

## Prueba clave para validar la transferencia

_(Completar por el especialista: ID, procedimiento resumido y resultado esperado.)_

## Límites conocidos y adaptaciones permitidas

| Aspecto | Puede adaptarse | Condición |
|---|---|---|
| Tarjeta | Sí | Actualizar pines y verificar niveles/ADC |
| Pines | Sí | Documentar en la réplica |
| Tópicos | Solo el segmento `<entorno>` | Mantener la estructura del contrato |
| Umbrales / tiempos | Sí | Justificar según el entorno |
| Etapas de potencia y protecciones | No sin revisión | Aprobación del instructor |

## Registro

- [`registro-transferencias.md`](registro-transferencias.md): tabla resumen de todas las sesiones.
- [`actas/`](actas/): un acta por equipo receptor (plantilla: [`plantillas/plantilla-transferencia.md`](../../../plantillas/plantilla-transferencia.md)).
