/*
  ============================================================
  PROJECT : Cloud Data Logger with ThingSpeak (graphs online)
  LEVEL   : Beginner
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    Uploads temperature, humidity and soil moisture to the free
    ThingSpeak cloud every 20 seconds. ThingSpeak draws graphs
    automatically and you can share them, embed them, or download
    the data as Excel/CSV for your project report.

  PARTS
    - ESP32 dev board
    - DHT22 (or DHT11)
    - Soil moisture sensor (capacitive recommended)

  WIRING
    DHT DATA  -> GPIO4
    DHT VCC   -> 3.3V
    Soil AO   -> GPIO34
    Soil VCC  -> 3.3V
    All GND   -> GND

  LIBRARIES
    - DHT sensor library by Adafruit
    - WiFi, HTTPClient (ESP32 board package)

  SETUP
    1. Free account at thingspeak.com -> New Channel.
    2. Enable Field 1 (Temperature), Field 2 (Humidity), Field 3 (Soil %).
    3. API Keys tab -> copy the WRITE API KEY below.

  HOW IT WORKS
    The ESP32 opens a web address like
    http://api.thingspeak.com/update?api_key=KEY&field1=25.3&field2=60&field3=45
    ThingSpeak stores the numbers with the time.

  TIPS
    - Free accounts accept one update every 15 seconds - don't go faster.
    - Calibrate SOIL_DRY / SOIL_WET with the soil module guide.
  ============================================================
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
String API_KEY = "YOUR_WRITE_API_KEY";

#define SOIL_PIN 34
#define SOIL_DRY 3000    // ESP32 reads 0-4095
#define SOIL_WET 1300
#define UPLOAD_INTERVAL 20000UL

DHT dht(4, DHT22);
unsigned long lastUpload = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi connected");
}

void loop() {
  if (millis() - lastUpload < UPLOAD_INTERVAL) return;
  lastUpload = millis();

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int soil = constrain(map(analogRead(SOIL_PIN), SOIL_DRY, SOIL_WET, 0, 100), 0, 100);
  if (isnan(t) || isnan(h)) {
    Serial.println("DHT read failed");
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    return;
  }

  String url = "http://api.thingspeak.com/update?api_key=" + API_KEY +
               "&field1=" + String(t, 1) +
               "&field2=" + String(h, 0) +
               "&field3=" + String(soil);

  HTTPClient http;
  http.begin(url);
  int code = http.GET();
  String reply = http.getString();
  http.end();

  Serial.printf("T=%.1f H=%.0f Soil=%d%%  -> HTTP %d, entry #%s\n", t, h, soil, code, reply.c_str());
  // reply "0" means the update was rejected (too fast or wrong key)
}
