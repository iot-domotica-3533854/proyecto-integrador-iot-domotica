/*
 * ------------------------------------------------------------------
 * Proyecto integrador IoT y domótica · Nodo 3 · Control de cargas y medición de corriente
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

const String BASE = String(ENTORNO) + "/" + NODO + "/";   // p. ej. "vivienda/cargas/"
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
bool canal[2] = {false, false};
const int PIN_CANAL[2] = {PIN_RELE_1, PIN_RELE_2};
unsigned long tSinMqtt = 0;
bool mqttPerdido = false;

void aplicarCanal(int i, bool on) {
  canal[i] = on;
  digitalWrite(PIN_CANAL[i], on ? NIVEL_ACTIVO : !NIVEL_ACTIVO);
  publicarEstado(i == 0 ? "canal1" : "canal2", on ? "ON" : "OFF");   // estado APLICADO, no solo ordenado
}

// Corriente RMS: se resta la componente continua (polarización) y se calcula el valor eficaz.
// TODO: documentar fórmula, FACTOR_A_POR_V y calibración contra instrumento de referencia.
float medirCorrienteRms() {
  double suma = 0, suma2 = 0;
  for (int i = 0; i < MUESTRAS_RMS; i++) {
    double v = analogRead(PIN_SCT);
    suma += v;
    suma2 += v * v;
    delayMicroseconds(PERIODO_MUESTREO_US);
  }
  double media = suma / MUESTRAS_RMS;
  double varianza = suma2 / MUESTRAS_RMS - media * media;
  if (varianza < 0) varianza = 0;
  double vRmsPin = sqrt(varianza) * VREF_ADC / ADC_MAX;   // voltios RMS en el pin
  double irms = vRmsPin * FACTOR_A_POR_V;
  return irms < UMBRAL_RUIDO_A ? 0.0 : irms;
}

void nodoSetup() {
  for (int i = 0; i < 2; i++) {
    pinMode(PIN_CANAL[i], OUTPUT);
    digitalWrite(PIN_CANAL[i], !NIVEL_ACTIVO);   // estado seguro: cargas desactivadas
  }
  pinMode(PIN_SCT, INPUT);
}

void suscribirOrdenes() { suscribir("canal1"); suscribir("canal2"); }
void publicarEstadosIniciales() {
  publicarEstado("canal1", canal[0] ? "ON" : "OFF");
  publicarEstado("canal2", canal[1] ? "ON" : "OFF");
  mqttPerdido = false;
}
void alPerderMqtt() { mqttPerdido = true; tSinMqtt = millis(); }

void nodoOrden(const String &topico, const String &payload) {
  int i = topico.endsWith("cmd/canal1") ? 0 : topico.endsWith("cmd/canal2") ? 1 : -1;
  if (i < 0) return;
  if (payload == "ON") aplicarCanal(i, true);
  else if (payload == "OFF") aplicarCanal(i, false);
}

void nodoLoop() {
  // Política ante pérdida de MQTT (definir y justificar en el diseño)
  if (APAGAR_SI_PIERDE_MQTT && mqttPerdido && millis() - tSinMqtt > T_SIN_MQTT_MS) {
    for (int i = 0; i < 2; i++) if (canal[i]) aplicarCanal(i, false);
    mqttPerdido = false;
  }
  if (millis() - tPublicacion < T_PUBLICACION_MS) return;
  tPublicacion = millis();
  seq++;
  publicarMedida("corriente", medirCorrienteRms(), "A");   // corriente RMS: no es potencia ni energía
}
