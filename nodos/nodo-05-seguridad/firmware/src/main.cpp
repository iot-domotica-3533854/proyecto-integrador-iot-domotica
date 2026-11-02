/*
 * ------------------------------------------------------------------
 * Proyecto integrador IoT y domótica · Nodo 5 · Seguridad, cámara IP y alarma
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

const String BASE = String(ENTORNO) + "/" + NODO + "/";   // p. ej. "vivienda/seguridad/"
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
enum Modo { DESARMADO, ARMADO, ALARMA };
const char *NOMBRE_MODO[] = {"desarmado", "armado", "alarma"};
Modo modo = DESARMADO;
bool movimiento = false, pirListo = false;
unsigned long tArranque = 0, tSirena = 0, tUltimaAlarma = 0;

void sirena(bool on) {
  digitalWrite(PIN_SIRENA, on ? NIVEL_ACTIVO : !NIVEL_ACTIVO);
  publicarEstado("sirena", on ? "ON" : "OFF");
}

void cambiarModo(Modo m) {
  modo = m;
  publicarEstado("modo", NOMBRE_MODO[m]);
}

void nodoSetup() {
  pinMode(PIN_SIRENA, OUTPUT);
  digitalWrite(PIN_SIRENA, !NIVEL_ACTIVO);   // estado seguro: sirena apagada
  pinMode(PIN_PIR, INPUT);
  tArranque = millis();
  Serial.println("[PIR] Esperando estabilizacion...");
}

void suscribirOrdenes() { suscribir("modo"); }
void publicarEstadosIniciales() {
  publicarEstado("modo", NOMBRE_MODO[modo]);
  publicarEstado("movimiento", movimiento ? "ON" : "OFF");
  publicarEstado("sirena", modo == ALARMA ? "ON" : "OFF");
}
void alPerderMqtt() {}   // definir y documentar: la detección y la sirena siguen operando localmente

void nodoOrden(const String &topico, const String &payload) {
  if (!topico.endsWith("cmd/modo")) return;
  if (payload == "desarmado") { sirena(false); cambiarModo(DESARMADO); }
  else if (payload == "armado" && modo == DESARMADO) cambiarModo(ARMADO);
}

void nodoLoop() {
  if (!pirListo) {
    if (millis() - tArranque < T_ESTABILIZACION_PIR_MS) return;
    pirListo = true;
    Serial.println("[PIR] Listo");
  }

  bool m = digitalRead(PIN_PIR) == HIGH;
  if (m != movimiento) {
    movimiento = m;
    publicarEstado("movimiento", m ? "ON" : "OFF");
    if (m) {
      seq++;
      char json[160];
      snprintf(json, sizeof(json), "{\"device\":\"%s\",\"evento\":\"movimiento\",\"modo\":\"%s\",\"seq\":%lu}",
               NODO_ID, NOMBRE_MODO[modo], (unsigned long)seq);
      publicarEvento("movimiento", json);
      // Alarma solo si está armado y fuera del tiempo de rearme (evita alarmas repetitivas)
      if (modo == ARMADO && millis() - tUltimaAlarma > T_REARME_MS) {
        cambiarModo(ALARMA);
        sirena(true);
        tSirena = tUltimaAlarma = millis();
      }
    }
  }

  // Duración máxima de la sirena
  if (modo == ALARMA && millis() - tSirena > T_MAX_SIRENA_MS) {
    sirena(false);
    cambiarModo(ARMADO);
  }
}
