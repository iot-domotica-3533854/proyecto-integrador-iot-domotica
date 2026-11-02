#pragma once
// ------------------------------------------------------------------
// Configuración NO secreta · Nodo 2 · Control de acceso RFID
// Documente cada valor en el README del nodo (secciones 3 y 5).
// ------------------------------------------------------------------
#define FIRMWARE_VERSION "n02-v0.1"
#define ENTORNO "vivienda"      // vivienda | restaurante | tienda | hospital | laboratorio
#define NODO "acceso"
#define NODO_ID "acceso_01"    // único en el broker del equipo

#define T_APERTURA_MS 5000UL       // tiempo de salida activa tras autorización
#define T_BLOQUEO_MS 3000UL        // ignorar el mismo tag durante este tiempo
#define NIVEL_ACTIVO HIGH          // nivel que activa el relé/indicador (verificar módulo)

// ---- Pines (completar y luego descomentar PINES_DEFINIDOS) ----
// #define PINES_DEFINIDOS
#define PIN_RC522_SS 5             // TODO: confirmar según tarjeta (SPI por defecto)
#define PIN_RC522_RST 22
#define PIN_SALIDA 26
