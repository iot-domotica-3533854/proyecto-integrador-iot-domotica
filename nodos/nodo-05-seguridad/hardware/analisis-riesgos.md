# Análisis de riesgos · Nodo 5 · Seguridad, cámara IP y alarma

| Riesgo | Causa | Consecuencia | Mitigación | Verificado |
|---|---|---|---|---|
| Sobretensión en GPIO | Módulo de 5 V o señal sin adaptar | Daño de la tarjeta | Verificar niveles, divisor o adaptador | [ ] |
| Cortocircuito | Cableado erróneo | Daño o calentamiento | Revisión desenergizada, comprobación con multímetro | [ ] |
| Pico inductivo | Desconexión de bobina (relé/válvula/sirena) | Reinicios, daño de transistor | Diodo de rueda libre, etapa de potencia | [ ] |
| Activación involuntaria | Estado indefinido al arrancar | Carga activada sin orden | Estado seguro antes de pinMode, nivel activo verificado | [ ] |

Riesgo específico del nodo: No accionar la sirena desde GPIO; usar etapa de potencia. Avisar antes de pruebas sonoras. Proteger las credenciales de la cámara y no exponer servicios a Internet. Considerar privacidad y consentimiento al captar vídeo.

Aprobación del instructor: [ ] Aprobado — Fecha: ____ — Observaciones: ____
