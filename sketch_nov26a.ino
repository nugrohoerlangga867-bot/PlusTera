/*
  ==========================================
  ESP32-C3 + AHT30 WOUND MONITORING
  Suhu Tubuh | Kelembaban Luka | Data Pasien
  Timer Luka + Notifikasi Web + ElegantOTA
  ==========================================
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Preferences.h>
#include <Adafruit_AHTX0.h>

#define ELEGANTOTA_USE_ASYNC 0
#include <ElegantOTA.h>

// ==========================================
// WIFI CONFIGURATION
// ==========================================

const char* ssid     = "abcdd";
const char* password = "12345678";

// ==========================================
// PIN CONFIGURATION
// ==========================================

#define SDA_PIN 8
#define SCL_PIN 9

// ==========================================
// OBJECT
// ==========================================

WebServer server(80);
Adafruit_AHTX0 aht;
Preferences prefs;

// ==========================================
// SENSOR DATA
// ==========================================

float temperature = NAN;   // dipakai sebagai suhu tubuh
float humidity    = NAN;   // dipakai sebagai kelembaban luka

bool sensorOK = false;

unsigned long lastSensorRead = 0;
unsigned long lastSensorRetry = 0;
const unsigned long sensorInterval = 2000;

// ==========================================
// DATA PASIEN (disimpan di flash ESP32)
// Disimpan sebagai JSON mentah yang dikelola oleh browser
// ==========================================

String patientsJson = "[]";
const size_t MAX_PATIENTS_JSON = 3500;

// ==========================================
// WIFI RECONNECT
// ==========================================

unsigned long lastReconnect = 0;
bool wasConnected = false;

unsigned long lastIpPrint = 0;

// Deklarasi fungsi (forward declaration)
void printWiFiInfo();

// ==========================================
// WEB DASHBOARD
// ==========================================

#include "index_html.h"   // berisi variabel webpage[]

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);
  delay(1500);

  Serial.println();
  Serial.println("==============================");
  Serial.println(" ESP32-C3 WOUND MONITORING");
  Serial.println("==============================");

  // ----------------------------------------
  // LOAD DATA PASIEN DARI FLASH
  // ----------------------------------------

  prefs.begin("wound", false);
  patientsJson = prefs.getString("pts", "[]");

  // ----------------------------------------
  // I2C INITIALIZATION
  // ----------------------------------------

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  Serial.println("Scan I2C...");
  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("Perangkat I2C ditemukan di 0x");
      Serial.println(addr, HEX);
      found++;
    }
  }
  if (found == 0) Serial.println("Tidak ada perangkat I2C! Cek kabel SDA/SCL/VCC/GND.");

  Serial.println("Initializing AHT30...");

  sensorOK = aht.begin(&Wire);

  if (sensorOK) {
    Serial.println("AHT30 DETECTED!");
  } else {
    Serial.println("AHT30 NOT DETECTED!");
  }

  // ----------------------------------------
  // WIFI CONNECTION
  // ----------------------------------------

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);

  WiFi.begin(ssid, password);

  WiFi.setSleep(false);                    // matikan power-save WiFi agar koneksi stabil
  WiFi.setTxPower(WIFI_POWER_8_5dBm);      // stabilkan WiFi di board ESP32-C3 mini

  Serial.print("Connecting WiFi");

  unsigned long startAttempt = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startAttempt < 20000) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    wasConnected = true;

    Serial.println("WIFI CONNECTED!");

    printWiFiInfo();

  } else {

    Serial.println("WiFi connection timeout!");
    Serial.println("Will reconnect automatically.");

  }

  // ----------------------------------------
  // WEB ROUTE
  // ----------------------------------------

  server.on("/", HTTP_GET, []() {

    // Kirim halaman per potongan kecil (chunked) supaya tidak terpotong
    size_t total = strlen_P(webpage);

    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "text/html; charset=utf-8", "");

    const size_t CHUNK = 1024;
    for (size_t i = 0; i < total; i += CHUNK) {
      size_t n = (total - i < CHUNK) ? (total - i) : CHUNK;
      server.sendContent_P(webpage + i, n);
      delay(1);
    }

    server.sendContent("");   // penutup chunked response

  });

  // ----------------------------------------
  // SENSOR DATA API
  // ----------------------------------------

  server.on("/data", HTTP_GET, []() {

    String json = "{";

    json += "\"temperature\":";

    if (sensorOK && !isnan(temperature)) {
      json += String(temperature, 2);
    } else {
      json += "null";
    }

    json += ",\"humidity\":";

    if (sensorOK && !isnan(humidity)) {
      json += String(humidity, 2);
    } else {
      json += "null";
    }

    json += ",\"sensor\":";
    json += sensorOK ? "true" : "false";

    json += ",\"wifi\":";
    json += WiFi.status() == WL_CONNECTED ? "true" : "false";

    json += ",\"ip\":\"";
    json += WiFi.localIP().toString();
    json += "\"";

    json += "}";

    server.sendHeader("Cache-Control", "no-store");
    server.send(
      200,
      "application/json",
      json
    );

  });

  // ----------------------------------------
  // PATIENT DATA API (GET = baca, POST = simpan)
  // ----------------------------------------

  server.on("/patients", HTTP_GET, []() {

    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", patientsJson);

  });

  server.on("/patients", HTTP_POST, []() {

    String body = server.arg("plain");

    if (body.length() > MAX_PATIENTS_JSON) {
      server.send(413, "text/plain", "Data terlalu besar");
      return;
    }

    if (!body.startsWith("[")) {
      server.send(400, "text/plain", "Format data tidak valid");
      return;
    }

    patientsJson = body;
    prefs.putString("pts", patientsJson);

    server.send(200, "application/json", "{\"ok\":true}");

  });

  // ----------------------------------------
  // ELEGANT OTA
  // ----------------------------------------

  ElegantOTA.begin(&server);

  // ----------------------------------------
  // START WEB SERVER
  // ----------------------------------------

  server.begin();

  Serial.println();
  Serial.println("WEB SERVER STARTED!");
  Serial.println("ELEGANT OTA READY!");

  if (WiFi.status() == WL_CONNECTED) {

    Serial.print("DASHBOARD: http://");
    Serial.println(WiFi.localIP());

    Serial.print("OTA: http://");
    Serial.print(WiFi.localIP());
    Serial.println("/update");

  }

  Serial.println("==============================");

}

// ==========================================
// LOOP
// ==========================================

void loop() {

  // WEB SERVER
  server.handleClient();

  // ELEGANT OTA
  ElegantOTA.loop();

  // ----------------------------------------
  // SENSOR READING
  // ----------------------------------------

  if (millis() - lastSensorRead >= sensorInterval) {

    lastSensorRead = millis();

    if (!sensorOK && millis() - lastSensorRetry >= 5000) {
      lastSensorRetry = millis();
      sensorOK = aht.begin(&Wire);
      Serial.println(sensorOK ? "AHT30 DETECTED!" : "AHT30 belum terdeteksi, cek kabel SDA/SCL...");
    }

    if (sensorOK) {

      sensors_event_t humidityEvent;
      sensors_event_t tempEvent;

      if (aht.getEvent(&humidityEvent, &tempEvent)) {

        temperature = tempEvent.temperature;
        humidity = humidityEvent.relative_humidity;

        Serial.print("Suhu Tubuh: ");
        Serial.print(temperature);
        Serial.print(" C | Kelembaban Luka: ");
        Serial.print(humidity);
        Serial.println(" %");

      } else {

        sensorOK = false;
        temperature = NAN;
        humidity = NAN;
        Serial.println("Gagal membaca AHT30, mencoba deteksi ulang...");

      }

    }

  }

  // ----------------------------------------
  // WIFI RECONNECT
  // ----------------------------------------

  if (WiFi.status() == WL_CONNECTED) {

    // Tampilkan alamat dashboard tiap 30 detik agar mudah dilihat di Serial Monitor
    if (millis() - lastIpPrint >= 30000) {
      lastIpPrint = millis();
      Serial.print(">>> DASHBOARD: http://");
      Serial.println(WiFi.localIP());
    }

    if (!wasConnected) {

      wasConnected = true;

      Serial.println("WiFi Reconnected!");

      printWiFiInfo();

    }

  } else {

    wasConnected = false;

    if (millis() - lastReconnect >= 15000) {

      lastReconnect = millis();

      Serial.println("WiFi disconnected. Reconnecting...");

      WiFi.disconnect(false);
      delay(200);
      WiFi.begin(ssid, password);

    }

  }

}

// ==========================================
// WIFI INFORMATION
// ==========================================

void printWiFiInfo() {

  Serial.println();
  Serial.println("==============================");

  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());

  Serial.print("MAC: ");
  Serial.println(WiFi.macAddress());

  Serial.println("==============================");

}