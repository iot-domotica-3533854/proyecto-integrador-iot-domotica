#pragma once
// ------------------------------------------------------------------
// Configuración NO secreta · Nodo 1 · Medición de variables ambientales
// Documente cada valor en el README del nodo (secciones 3 y 5).
// ------------------------------------------------------------------
#define FIRMWARE_VERSION "n01-v0.1"
#define ENTORNO "vivienda"      // vivienda | restaurante | tienda | hospital | laboratorio
#define NODO "ambiental"
#define NODO_ID "ambiental_01"    // único en el broker del equipo

#define T_PUBLICACION_MS 10000UL   // intervalo de publicación (respetar el mínimo del DHT11)
#define TEMP_MIN 0.0f              // rangos plausibles: ajustar según ficha y entorno
#define TEMP_MAX 50.0f
#define HUM_MIN 20.0f
#define HUM_MAX 90.0f

// ---- Pines (completar y luego descomentar PINES_DEFINIDOS) ----
// #define PINES_DEFINIDOS
#define PIN_DHT 4                  // TODO: confirmar; I2C del TSL2591 usa los pines por defecto de la tarjeta
