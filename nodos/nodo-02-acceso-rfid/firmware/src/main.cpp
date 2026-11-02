/*
 * ------------------------------------------------------------------
 * Proyecto integrador IoT y domótica · Nodo 2 · Control de acceso RFID
 * Esqueleto de firmware de partida (no validado en hardware).
 *
 * Estructura:
 *   1. Infraestructura común: Wi-Fi, MQTT, disponibilidad (LWT),
 *      publicación con formato del contrato de tópicos.
 *   2. Bloque específico del nodo: completar y justificar en el README.
 *
 * Principio de diseño: la lógica local (lecturas, estados seguros,
 * temporizadores) NUNCA debe bloquearse esperando a la red.
 *
 * Antes de compilar:
 *   - Copie include/secrets.example.h como include/secrets.h (no se versiona).
 *   - Complete los pines en include/config.h según hardware/tabla-pines.md.
 * ------------------------------------------------------------------
 */
#include <Arduino.h>
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif
#include <PubSubClient.h>
#include "config.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Falta include/secrets.h: copie include/secrets.example.h como include/secrets.h y complete sus datos locales."
#endif

#ifndef PINES_DEFINIDOS
#error "Complete los pines en include/config.h (ver hardware/tabla-pines.md) y descomente #define PINES_DEFINIDOS"
#endif

// ---------------- Infraestructura común ----------------
WiFiClient clienteWifi;
PubSubClient mqtt(clienteWifi);

const String BASE = String(ENTORNO) + "/" + NODO + "/";   // p. ej. "vivienda/acceso/"
const String T_DISPONIBILIDAD = BASE + "disponibilidad";

uint32_t seq = 0;                 // número de secuencia de publicaciones
unsigned long tPublicacion = 0;   // última publicación periódica
unsigned long tReintentoMqtt = 0;
unsigned long tReintentoWifi = 0;

// Prototipos
void nodoSetup();
void nodoLoop();
void suscribirOrdenes();
void publicarEstadosIniciales();
void nodoOrden(const String &topico, const String &payload);
void alPerderMqtt();

void publicarMedida(const char *variable, float valor, const char *unidad) {
  char payload[180];
  snprintf(payload, sizeof(payload),
           "{\"device\":\"%s\",\"variable\":\"%s\",\"value\":%.2f,\"unit\":\"%s\",\"seq\":%lu}",
           NODO_ID, variable, valor, unidad, (unsigned long)seq);
  String topico = BASE + "tele/" + variable;
  mqtt.publish(topico.c_str(), payload, false);
  Serial.printf("[TELE] %s %s\n", topico.c_str(), payload);
}

void publicarEstado(const char *nombre, const char *valor) {
  String topico = BASE + "estado/" + nombre;
  mqtt.publish(topico.c_str(), valor, true);   // retenido: el último estado conocido
  Serial.printf("[ESTADO] %s = %s\n", topico.c_str(), valor);
}

void publicarEvento(const char *nombre, const char *json) {
  String topico = BASE + "evento/" + nombre;
  mqtt.publish(topico.c_str(), json, false);
  Serial.printf("[EVENTO] %s %s\n", topico.c_str(), json);
}

void suscribir(const char *orden) {
  String topico = BASE + "cmd/" + orden;
  mqtt.subscribe(topico.c_str(), 1);
}

void alRecibirMensaje(char *topic, byte *payload, unsigned int len) {
  String t(topic);
  String p;
  for (unsigned int i = 0; i < len; i++) p += (char)payload[i];
  p.trim();
  Serial.printf("[CMD] %s <- %s\n", t.c_str(), p.c_str());
  nodoOrden(t, p);
}

void iniciarWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("[WiFi] Conectando");
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000UL) {
    delay(500);
    Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print(" OK, IP ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println(" sin conexion; el nodo sigue funcionando en modo local");
  }
}

bool conectarMqtt() {
  // LWT: si el nodo se desconecta sin avisar, el broker publica "offline" retenido.
  if (mqtt.connect(NODO_ID, MQTT_USER, MQTT_PASS, T_DISPONIBILIDAD.c_str(), 1, true, "offline")) {
    mqtt.publish(T_DISPONIBILIDAD.c_str(), "online", true);
    suscribirOrdenes();
    publicarEstadosIniciales();
    return true;
  }
  return false;
}

void mantenerConectividad() {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - tReintentoWifi > 10000UL) {
      tReintentoWifi = millis();
      Serial.println("[WiFi] Reintentando...");
      WiFi.reconnect();
    }
    return;
  }
  if (!mqtt.connected()) {
    static bool estabaConectado = false;
    if (estabaConectado) { alPerderMqtt(); estabaConectado = false; }
    if (millis() - tReintentoMqtt > 5000UL) {
      tReintentoMqtt = millis();
      if (conectarMqtt()) {
        Serial.println("[MQTT] Conectado");
        estabaConectado = true;
      } else {
        Serial.printf("[MQTT] Fallo de conexion, rc=%d\n", mqtt.state());
      }
    }
  } else {
    mqtt.loop();
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("\n=== %s (%s) ===\n", NODO_ID, FIRMWARE_VERSION);
  nodoSetup();                       // primero: estados seguros de actuadores
  iniciarWifi();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(alRecibirMensaje);
  mqtt.setBufferSize(512);
}

void loop() {
  mantenerConectividad();
  nodoLoop();                        // lógica local: siempre se ejecuta
}

// =================================================================
// Bloque específico del nodo
// =================================================================
#include <SPI.h>
#include <MFRC522.h>

MFRC522 rfid(PIN_RC522_SS, PIN_RC522_RST);

// Tags de prueba autorizados: UID (hex, mayúsculas) -> alias.
// NO asociar a personas reales. Registrar los UID leídos por el monitor serie.
struct TagPrueba { const char *uid; const char *alias; };
const TagPrueba TAGS_AUTORIZADOS[] = {
  {"00000000", "tag_prueba_A"},   // TODO: reemplazar por el UID del tag de prueba A
  {"00000001", "tag_prueba_B"},   // TODO: reemplazar por el UID del tag de prueba B
};

enum Estado { REPOSO, AUTORIZADO, FALLO };
Estado estado = REPOSO;
unsigned long tApertura = 0, tUltimaLectura = 0, tChequeoLector = 0;
String ultimoUid;

void salida(bool activa) {
  digitalWrite(PIN_SALIDA, activa ? NIVEL_ACTIVO : !NIVEL_ACTIVO);
  publicarEstado("salida", activa ? "ACTIVA" : "INACTIVA");
}

String uidHex() {
  String s;
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) s += "0";
    s += String(rfid.uid.uidByte[i], HEX);
  }
  s.toUpperCase();
  return s;
}

const char *buscarAlias(const String &uid) {
  for (const auto &t : TAGS_AUTORIZADOS) if (uid == t.uid) return t.alias;
  return nullptr;
}

void publicarLectura(const char *alias, const char *resultado) {
  char json[160];
  snprintf(json, sizeof(json), "{\"device\":\"%s\",\"tag\":\"%s\",\"resultado\":\"%s\",\"seq\":%lu}",
           NODO_ID, alias, resultado, (unsigned long)seq);
  publicarEvento("lectura", json);
}

void abrir(const char *alias) {
  publicarLectura(alias, "autorizado");
  salida(true);
  estado = AUTORIZADO;
  tApertura = millis();
}

void nodoSetup() {
  pinMode(PIN_SALIDA, OUTPUT);
  digitalWrite(PIN_SALIDA, !NIVEL_ACTIVO);   // estado seguro al arrancar: salida inactiva
  SPI.begin();
  rfid.PCD_Init();
  rfid.PCD_DumpVersionToSerial();
}

void suscribirOrdenes() { suscribir("salida"); }
void publicarEstadosIniciales() { publicarEstado("salida", estado == AUTORIZADO ? "ACTIVA" : "INACTIVA"); }
void alPerderMqtt() {}   // la autorización es local; la pérdida de red no abre la salida

void nodoOrden(const String &topico, const String &payload) {
  // Apertura remota: Home Assistant debe pedir confirmación antes de enviarla
  if (topico.endsWith("cmd/salida") && payload == "ABRIR" && estado == REPOSO) {
    seq++;
    abrir("remoto");
  }
}

void nodoLoop() {
  // 1. Cierre por tiempo
  if (estado == AUTORIZADO && millis() - tApertura > T_APERTURA_MS) {
    salida(false);
    estado = REPOSO;
  }
  // 2. Supervisión del lector (registro de versión 0x00 o 0xFF = sin respuesta)
  if (millis() - tChequeoLector > 5000UL) {
    tChequeoLector = millis();
    byte v = rfid.PCD_ReadRegister(MFRC522::VersionReg);
    bool fallo = (v == 0x00 || v == 0xFF);
    if (fallo && estado != FALLO) {
      estado = FALLO;
      salida(false);
      publicarEvento("error", "{\"device\":\"" NODO_ID "\",\"error\":\"lector_sin_respuesta\"}");
    } else if (!fallo && estado == FALLO) {
      rfid.PCD_Init();
      estado = REPOSO;
    }
  }
  if (estado != REPOSO) return;     // no se aceptan lecturas durante apertura o fallo

  // 3. Lectura de tag
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;
  String uid = uidHex();
  rfid.PICC_HaltA();
  if (uid == ultimoUid && millis() - tUltimaLectura < T_BLOQUEO_MS) return;   // lectura repetida
  ultimoUid = uid;
  tUltimaLectura = millis();
  seq++;
  Serial.printf("[RFID] UID leido: %s\n", uid.c_str());   // solo en serie, no se publica

  const char *alias = buscarAlias(uid);
  if (alias) abrir(alias);
  else publicarLectura("desconocido", "denegado");
}
