# Análisis de riesgos · Nodo 4 · Riego, humedad del suelo y caudal

| Riesgo | Causa | Consecuencia | Mitigación | Verificado |
|---|---|---|---|---|
| Sobretensión en GPIO | Módulo de 5 V o señal sin adaptar | Daño de la tarjeta | Verificar niveles, divisor o adaptador | [ ] |
| Cortocircuito | Cableado erróneo | Daño o calentamiento | Revisión desenergizada, comprobación con multímetro | [ ] |
| Pico inductivo | Desconexión de bobina (relé/válvula/sirena) | Reinicios, daño de transistor | Diodo de rueda libre, etapa de potencia | [ ] |
| Activación involuntaria | Estado indefinido al arrancar | Carga activada sin orden | Estado seguro antes de pinMode, nivel activo verificado | [ ] |

Riesgo específico del nodo: No accionar electroválvulas directamente desde GPIO. Dimensionar fuente y etapa de potencia, proteger transitorios y controlar el agua para evitar fugas.

Aprobación del instructor: [ ] Aprobado — Fecha: ____ — Observaciones: ____
