#pragma once
// ------------------------------------------------------------------
// Configuración NO secreta · Nodo 5 · Seguridad, cámara IP y alarma
// Documente cada valor en el README del nodo (secciones 3 y 5).
// ------------------------------------------------------------------
#define FIRMWARE_VERSION "n05-v0.1"
#define ENTORNO "vivienda"      // vivienda | restaurante | tienda | hospital | laboratorio
#define NODO "seguridad"
#define NODO_ID "seguridad_01"    // único en el broker del equipo

#define NIVEL_ACTIVO HIGH          // nivel que activa la etapa de la sirena
#define T_ESTABILIZACION_PIR_MS 60000UL   // según ficha del HC-SR501
#define T_MAX_SIRENA_MS 10000UL    // duración máxima de la sirena en pruebas
#define T_REARME_MS 30000UL        // tiempo mínimo entre alarmas

// ---- Pines (completar y luego descomentar PINES_DEFINIDOS) ----
// #define PINES_DEFINIDOS
#define PIN_PIR 27                 // TODO: confirmar
#define PIN_SIRENA 26
