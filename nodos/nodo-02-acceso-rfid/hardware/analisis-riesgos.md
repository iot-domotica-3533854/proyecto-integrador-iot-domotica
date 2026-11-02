# Análisis de riesgos · Nodo 2 · Control de acceso RFID

| Riesgo | Causa | Consecuencia | Mitigación | Verificado |
|---|---|---|---|---|
| Sobretensión en GPIO | Módulo de 5 V o señal sin adaptar | Daño de la tarjeta | Verificar niveles, divisor o adaptador | [ ] |
| Cortocircuito | Cableado erróneo | Daño o calentamiento | Revisión desenergizada, comprobación con multímetro | [ ] |
| Pico inductivo | Desconexión de bobina (relé/válvula/sirena) | Reinicios, daño de transistor | Diodo de rueda libre, etapa de potencia | [ ] |
| Activación involuntaria | Estado indefinido al arrancar | Carga activada sin orden | Estado seguro antes de pinMode, nivel activo verificado | [ ] |

Riesgo específico del nodo: Los UID RFID no son una credencial criptográfica robusta; usar solo tags de prueba. La salida debe ser de baja tensión y no debe confundirse con confirmación física de puerta.

Aprobación del instructor: [ ] Aprobado — Fecha: ____ — Observaciones: ____
