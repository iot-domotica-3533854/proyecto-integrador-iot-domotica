# Tabla de pines · Nodo 1 · Medición de variables ambientales

Tarjeta: _(modelo exacto)_ · Versión del esquema: _v0.1_ · Fecha: _AAAA-MM-DD_

| Señal / módulo | Pin de la tarjeta | Función | Observaciones |
|---|---|---|---|
| DHT11 DATA | GPIO ? | Entrada/salida digital | Resistencia de pull-up según módulo |
| TSL2591 SDA | GPIO ? | I2C SDA |  |
| TSL2591 SCL | GPIO ? | I2C SCL |  |
| VCC sensores | 3V3 | Alimentación | Verificar tensión admitida por cada módulo |

Comprobaciones antes de energizar:

- [ ] Ningún pin usado es de arranque (strapping) o de la memoria flash, o se justifica.
- [ ] Niveles lógicos compatibles (3,3 V) o adaptación documentada.
- [ ] Coincide con `firmware/include/config.h`.
