# Tabla de pines · Nodo 5 · Seguridad, cámara IP y alarma

Tarjeta: _(modelo exacto)_ · Versión del esquema: _v0.1_ · Fecha: _AAAA-MM-DD_

| Señal / módulo | Pin de la tarjeta | Función | Observaciones |
|---|---|---|---|
| PIR OUT | GPIO ? | Entrada digital | Verificar nivel de salida del módulo |
| Etapa sirena | GPIO ? | Salida digital a relé/MOSFET | Estado seguro: apagada |
| 12 V sirena | Fuente externa | Potencia | Protección según tipo de carga |
| VCC PIR | 5V / 3V3 según módulo | Alimentación | Consultar ficha |

Comprobaciones antes de energizar:

- [ ] Ningún pin usado es de arranque (strapping) o de la memoria flash, o se justifica.
- [ ] Niveles lógicos compatibles (3,3 V) o adaptación documentada.
- [ ] Coincide con `firmware/include/config.h`.
