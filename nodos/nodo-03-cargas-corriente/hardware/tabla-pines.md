# Tabla de pines · Nodo 3 · Control de cargas y medición de corriente

Tarjeta: _(modelo exacto)_ · Versión del esquema: _v0.1_ · Fecha: _AAAA-MM-DD_

| Señal / módulo | Pin de la tarjeta | Función | Observaciones |
|---|---|---|---|
| Relé canal 1 IN | GPIO ? | Salida digital | Verificar nivel activo |
| Relé canal 2 IN | GPIO ? | Salida digital |  |
| SCT013 (acondicionado) | GPIO ? (ADC) | Entrada analógica | Nunca conectar el SCT013 directo al GPIO |
| VCC relé | 5V / fuente externa | Alimentación | Masa común si corresponde |

Comprobaciones antes de energizar:

- [ ] Ningún pin usado es de arranque (strapping) o de la memoria flash, o se justifica.
- [ ] Niveles lógicos compatibles (3,3 V) o adaptación documentada.
- [ ] Coincide con `firmware/include/config.h`.
