# Tabla de pines · Nodo 4 · Riego, humedad del suelo y caudal

Tarjeta: _(modelo exacto)_ · Versión del esquema: _v0.1_ · Fecha: _AAAA-MM-DD_

| Señal / módulo | Pin de la tarjeta | Función | Observaciones |
|---|---|---|---|
| Higrómetro AOUT | GPIO ? (ADC) | Entrada analógica | Verificar tensión de salida vs. ADC |
| YF-S401 señal | GPIO ? | Entrada digital con interrupción | Verificar nivel lógico y pull-up |
| Etapa válvula | GPIO ? | Salida digital a relé/MOSFET | Estado seguro: cerrada |
| 12 V válvula | Fuente externa | Potencia | Diodo de rueda libre en la bobina |

Comprobaciones antes de energizar:

- [ ] Ningún pin usado es de arranque (strapping) o de la memoria flash, o se justifica.
- [ ] Niveles lógicos compatibles (3,3 V) o adaptación documentada.
- [ ] Coincide con `firmware/include/config.h`.
