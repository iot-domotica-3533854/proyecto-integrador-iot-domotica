#pragma once
// ------------------------------------------------------------------
// Configuración NO secreta · Nodo 4 · Riego, humedad del suelo y caudal
// Documente cada valor en el README del nodo (secciones 3 y 5).
// ------------------------------------------------------------------
#define FIRMWARE_VERSION "n04-v0.1"
#define ENTORNO "vivienda"      // vivienda | restaurante | tienda | hospital | laboratorio
#define NODO "riego"
#define NODO_ID "riego_01"    // único en el broker del equipo

#define T_PUBLICACION_MS 5000UL
#define NIVEL_ACTIVO HIGH          // nivel que abre la válvula a través de la etapa de potencia
#define RIEGO_AUTOMATICO true
#define UMBRAL_INICIO_PCT 35.0     // histéresis: iniciar por debajo de...
#define UMBRAL_FIN_PCT 55.0        // ...y terminar por encima de
#define T_MAX_RIEGO_MS 60000UL     // tiempo máximo de riego
#define T_SIN_FLUJO_MS 8000UL      // cerrar si no hay pulsos durante el riego
#define T_PAUSA_MS 300000UL        // pausa mínima entre riegos

// Calibración (medir en el sustrato y con recipiente graduado)
#define SECO_RAW 3000              // lectura ADC en sustrato seco
#define HUMEDO_RAW 1300            // lectura ADC en sustrato saturado
#define PULSOS_POR_LITRO 1000.0f   // VALOR PROVISIONAL: calibrar con volumen conocido y documentar

// ---- Pines (completar y luego descomentar PINES_DEFINIDOS) ----
// #define PINES_DEFINIDOS
#define PIN_HUMEDAD 34             // TODO: confirmar
#define PIN_CAUDAL 27
#define PIN_VALVULA 26
