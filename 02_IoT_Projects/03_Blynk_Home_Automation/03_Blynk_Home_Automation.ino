/*
  ============================================================
  PROJECT : Blynk IoT Home Automation (control from anywhere)
  LEVEL   : Intermediate
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    Control 4 relays and watch temperature / humidity from the
    Blynk app - from anywhere in the world, not only home WiFi.

  PARTS
    - ESP32 dev board
    - 4-channel relay module
    - DHT11 or DHT22

  WIRING
    Relay IN1 -> GPIO23
    Relay IN2 -> GPIO22
    Relay IN3 -> GPIO21
    Relay IN4 -> GPIO19
    DHT DATA  -> GPIO4
    Relay VCC -> VIN,  DHT VCC -> 3.3V,  all GND together

  LIBRARIES
    - Blynk by Volodymyr Shymanskyy (version 1.x)
    - DHT sensor library by Adafruit

  SETUP
    1. Create a free account at blynk.cloud and make a new Template (hardware ESP32, WiFi).
    2. Datastreams: V0-V3 = Integer 0-1 (switches), V4 = Double (temp), V5 = Double (humidity).
    3. Web dashboard / phone app: add 4 Switch widgets (V0-V3) and 2 Gauges (V4, V5).
    4. Add a Device from the template, copy the 3 lines (TEMPLATE_ID, TEMPLATE_NAME, AUTH_TOKEN) below.

  HOW IT WORKS
    - BLYNK_WRITE(Vx) runs when you press a switch in the app.
    - A BlynkTimer sends sensor values every 5 s.
    - BLYNK_CONNECTED syncs switches after reconnecting.

  TIPS
    - The 3 #define BLYNK lines MUST be above #include <BlynkSimpleEsp32.h>.
    - Never call delay() in loop() with Blynk - use the timer.
  ============================================================
*/

#define BLYNK_TEMPLATE_ID   "TMPLxxxxxxxxx"
#define BLYNK_TEMPLATE_NAME "Home Automation"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

const int relayPins[4] = {23, 22, 21, 19};
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

DHT dht(4, DHT22);
BlynkTimer timer;

void setRelay(int i, int value) {
  digitalWrite(relayPins[i], value ? RELAY_ON : RELAY_OFF);
}

BLYNK_WRITE(V0) { setRelay(0, param.asInt()); }
BLYNK_WRITE(V1) { setRelay(1, param.asInt()); }
BLYNK_WRITE(V2) { setRelay(2, param.asInt()); }
BLYNK_WRITE(V3) { setRelay(3, param.asInt()); }

BLYNK_CONNECTED() {
  Blynk.syncVirtual(V0, V1, V2, V3);
}

void sendSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) return;
  Blynk.virtualWrite(V4, t);
  Blynk.virtualWrite(V5, h);
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], RELAY_OFF);
  }
  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(5000L, sendSensors);
}

void loop() {
  Blynk.run();
  timer.run();
}
