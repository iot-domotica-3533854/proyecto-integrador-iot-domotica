# Análisis de riesgos · Nodo 3 · Control de cargas y medición de corriente

| Riesgo | Causa | Consecuencia | Mitigación | Verificado |
|---|---|---|---|---|
| Sobretensión en GPIO | Módulo de 5 V o señal sin adaptar | Daño de la tarjeta | Verificar niveles, divisor o adaptador | [ ] |
| Cortocircuito | Cableado erróneo | Daño o calentamiento | Revisión desenergizada, comprobación con multímetro | [ ] |
| Pico inductivo | Desconexión de bobina (relé/válvula/sirena) | Reinicios, daño de transistor | Diodo de rueda libre, etapa de potencia | [ ] |
| Activación involuntaria | Estado indefinido al arrancar | Carga activada sin orden | Estado seguro antes de pinMode, nivel activo verificado | [ ] |

Riesgo específico del nodo: No manipular conductores de red expuestos. La adquisición del SCT013 debe ser revisada por el instructor y contar con acondicionamiento y protección del ADC. Priorizar cargas de baja tensión.

Aprobación del instructor: [ ] Aprobado — Fecha: ____ — Observaciones: ____
