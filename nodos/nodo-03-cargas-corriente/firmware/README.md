# Firmware · Nodo 3 · Control de cargas y medición de corriente

Proyecto PlatformIO de referencia. Es un esqueleto de partida con la infraestructura común (Wi-Fi, MQTT, disponibilidad, formato de mensajes) y la estructura del bloque específico del nodo. Debe completarse, probarse y justificarse; no está validado en hardware.

## Estructura

```
firmware/
├── platformio.ini            # tarjeta, framework y bibliotecas
├── include/
│   ├── config.h              # configuración NO secreta: entorno, pines, tiempos, umbrales
│   └── secrets.example.h     # plantilla de credenciales -> copiar como secrets.h (no se versiona)
└── src/
    └── main.cpp              # infraestructura común + bloque específico del nodo
```

## Compilar y cargar (PlatformIO)

```bash
cd nodos/nodo-03-cargas-corriente/firmware
cp include/secrets.example.h include/secrets.h     # Windows: copy include\secrets.example.h include\secrets.h
pio run                                            # compilar
pio run -t upload                                  # cargar
pio device monitor -b 115200                       # monitor serie
```

El firmware no compila hasta que se completen los pines y se descomente `#define PINES_DEFINIDOS` en `config.h`: es intencional, para que la asignación de pines sea una decisión documentada.

## Arduino IDE

Cree una carpeta `nodo03/` con `nodo03.ino` (contenido de `src/main.cpp`), `config.h` y `secrets.h` en la misma carpeta, e instale las bibliotecas indicadas en `platformio.ini` desde el gestor de bibliotecas.

## Bibliotecas

Fije la versión exacta tras validar (`pio pkg list`) y regístrela en la bitácora, por ejemplo `knolleary/PubSubClient@2.8`.

## Reglas

- Nunca suba `include/secrets.h` (está en `.gitignore`).
- Cada versión probada en hardware se identifica con un commit y, al aprobar, con un tag `n03-vX.Y`.
- Cambios de tópicos o payloads: actualizar el README del nodo (sección 5) y el contrato común.
