/*
 * ------------------------------------------------------------------
 * Proyecto integrador IoT y domótica · Nodo 4 · Riego, humedad del suelo y caudal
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

const String BASE = String(ENTORNO) + "/" + NODO + "/";   // p. ej. "vivienda/riego/"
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
enum Modo { INACTIVO, RIEGO, PAUSA, FALLO };
const char *NOMBRE_MODO[] = {"inactivo", "riego", "pausa", "fallo"};
Modo modo = INACTIVO;

volatile uint32_t pulsos = 0;
uint32_t pulsosRiego = 0, pulsosPrevios = 0;
unsigned long tInicioRiego = 0, tFinRiego = 0, tUltimoPulso = 0, tCaudal = 0;
float humedad = NAN, caudalLmin = 0;

void IRAM_ATTR alPulso() { pulsos = pulsos + 1; }

float leerHumedadPct() {
  // Higrómetro capacitivo: a mayor humedad, menor lectura. Calibrar SECO_RAW y HUMEDO_RAW en el sustrato real.
  int raw = analogRead(PIN_HUMEDAD);
  float pct = 100.0 * (SECO_RAW - raw) / (float)(SECO_RAW - HUMEDO_RAW);
  return constrain(pct, 0, 100);
}

void valvula(bool abrir) {
  digitalWrite(PIN_VALVULA, abrir ? NIVEL_ACTIVO : !NIVEL_ACTIVO);
  publicarEstado("valvula", abrir ? "ON" : "OFF");
}

void cambiarModo(Modo m) {
  modo = m;
  publicarEstado("modo", NOMBRE_MODO[m]);
}

void iniciarRiego() {
  noInterrupts(); pulsosRiego = pulsos; interrupts();
  tInicioRiego = tUltimoPulso = millis();
  valvula(true);
  cambiarModo(RIEGO);
}

void terminarRiego(Modo siguiente) {
  valvula(false);
  tFinRiego = millis();
  noInterrupts(); uint32_t p = pulsos; interrupts();
  seq++;
  publicarMedida("volumen", (p - pulsosRiego) / PULSOS_POR_LITRO, "L");
  cambiarModo(siguiente);
}

void nodoSetup() {
  pinMode(PIN_VALVULA, OUTPUT);
  digitalWrite(PIN_VALVULA, !NIVEL_ACTIVO);   // estado seguro: válvula cerrada
  pinMode(PIN_CAUDAL, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_CAUDAL), alPulso, FALLING);
}

void suscribirOrdenes() { suscribir("valvula"); }
void publicarEstadosIniciales() {
  publicarEstado("valvula", modo == RIEGO ? "ON" : "OFF");
  publicarEstado("modo", NOMBRE_MODO[modo]);
}
void alPerderMqtt() {}   // la automatización y las protecciones son locales

void nodoOrden(const String &topico, const String &payload) {
  if (!topico.endsWith("cmd/valvula")) return;
  if (payload == "ON" && (modo == INACTIVO || modo == PAUSA)) iniciarRiego();   // manual, con las mismas protecciones
  else if (payload == "OFF") {
    if (modo == RIEGO) terminarRiego(INACTIVO);
    else cambiarModo(INACTIVO);   // OFF también rearma tras un FALLO
  }
}

void nodoLoop() {
  // Caudal: se calcula cada segundo a partir de los pulsos
  if (millis() - tCaudal >= 1000UL) {
    noInterrupts(); uint32_t p = pulsos; interrupts();
    uint32_t dp = p - pulsosPrevios;
    pulsosPrevios = p;
    caudalLmin = (dp / PULSOS_POR_LITRO) * 60.0 * 1000.0 / (millis() - tCaudal);
    tCaudal = millis();
    if (dp > 0) tUltimoPulso = millis();
  }

  // Protecciones durante el riego (independientes de la red)
  if (modo == RIEGO) {
    if (millis() - tInicioRiego > T_MAX_RIEGO_MS) terminarRiego(PAUSA);            // tiempo máximo
    else if (millis() - tUltimoPulso > T_SIN_FLUJO_MS) {                           // sin flujo
      publicarEvento("error", "{\"device\":\"" NODO_ID "\",\"error\":\"sin_flujo\"}");
      terminarRiego(FALLO);
    }
  }
  if (modo == PAUSA && millis() - tFinRiego > T_PAUSA_MS) cambiarModo(INACTIVO);

  if (millis() - tPublicacion < T_PUBLICACION_MS) return;
  tPublicacion = millis();
  seq++;
  humedad = leerHumedadPct();
  publicarMedida("humedad_suelo", humedad, "%");
  if (modo == RIEGO) publicarMedida("caudal", caudalLmin, "L/min");

  // Automatización local con histéresis
  if (RIEGO_AUTOMATICO && modo == INACTIVO && humedad < UMBRAL_INICIO_PCT) iniciarRiego();
  else if (modo == RIEGO && humedad >= UMBRAL_FIN_PCT) terminarRiego(PAUSA);
}
