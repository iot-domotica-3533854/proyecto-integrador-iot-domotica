#pragma once
// ------------------------------------------------------------------
// Configuración NO secreta · Nodo 3 · Control de cargas y medición de corriente
// Documente cada valor en el README del nodo (secciones 3 y 5).
// ------------------------------------------------------------------
#define FIRMWARE_VERSION "n03-v0.1"
#define ENTORNO "vivienda"      // vivienda | restaurante | tienda | hospital | laboratorio
#define NODO "cargas"
#define NODO_ID "cargas_01"    // único en el broker del equipo

#define T_PUBLICACION_MS 5000UL
#define NIVEL_ACTIVO LOW           // muchos módulos de relé se activan con nivel bajo: verificar
#define APAGAR_SI_PIERDE_MQTT false // política ante pérdida de broker (justificar)
#define T_SIN_MQTT_MS 60000UL

// Medición (documentar y calibrar)
#define MUESTRAS_RMS 1000
#define PERIODO_MUESTREO_US 200    // 1000 muestras x 200 us = 200 ms (varios ciclos de 60 Hz)
#define VREF_ADC 3.3
#define ADC_MAX 4095.0             // ESP32: 12 bits. Wemos D1 (ESP8266): 1023.0
#define FACTOR_A_POR_V 30.0        // TODO: según variante SCT013 y acondicionamiento; calibrar
#define UMBRAL_RUIDO_A 0.05        // por debajo se reporta 0 (medir en reposo)

// ---- Pines (completar y luego descomentar PINES_DEFINIDOS) ----
// #define PINES_DEFINIDOS
#define PIN_RELE_1 26              // TODO: confirmar
#define PIN_RELE_2 27
#define PIN_SCT 34                 // entrada solo ADC; verificar compatibilidad con Wi-Fi
