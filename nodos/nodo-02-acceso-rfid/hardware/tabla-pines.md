# Tabla de pines · Nodo 2 · Control de acceso RFID

Tarjeta: _(modelo exacto)_ · Versión del esquema: _v0.1_ · Fecha: _AAAA-MM-DD_

| Señal / módulo | Pin de la tarjeta | Función | Observaciones |
|---|---|---|---|
| RC522 SDA/SS | GPIO ? | SPI CS |  |
| RC522 SCK | GPIO ? | SPI SCK |  |
| RC522 MOSI | GPIO ? | SPI MOSI |  |
| RC522 MISO | GPIO ? | SPI MISO |  |
| RC522 RST | GPIO ? | Salida digital |  |
| Salida apertura | GPIO ? | Salida digital a relé/indicador | Estado seguro: desactivado |
| VCC RC522 | 3V3 | Alimentación | Comprobar tensión del módulo |

Comprobaciones antes de energizar:

- [ ] Ningún pin usado es de arranque (strapping) o de la memoria flash, o se justifica.
- [ ] Niveles lógicos compatibles (3,3 V) o adaptación documentada.
- [ ] Coincide con `firmware/include/config.h`.
