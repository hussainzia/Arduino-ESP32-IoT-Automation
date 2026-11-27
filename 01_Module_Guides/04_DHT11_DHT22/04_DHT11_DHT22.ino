/*
  ============================================================
  PROJECT : Temperature & Humidity Sensor (DHT11 / DHT22)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano / ESP32
  ============================================================
  ABOUT
    Reads air temperature (C) and relative humidity (%).
    DHT11: cheap, 0-50 C, +-2 C.  DHT22: better, -40-80 C, +-0.5 C.

  PARTS
    - Arduino UNO
    - DHT11 or DHT22 (module with 3 pins)

  WIRING
    DHT VCC  -> 5V   (3.3V on ESP32)
    DHT DATA -> D2
    DHT GND  -> GND

  LIBRARIES
    - DHT sensor library by Adafruit (also installs Adafruit Unified Sensor)

  HOW IT WORKS
    1. Change DHTTYPE to DHT11 or DHT22.
    2. The sensor is slow: read it at most once every 2 seconds.

  TIPS
    - "Failed to read" means wrong pin, wrong DHTTYPE or a bare sensor without a 10k pull-up resistor.
  ============================================================
*/

#include <DHT.h>

#define DHTPIN  2
#define DHTTYPE DHT11      // change to DHT22 if you have one

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  delay(2000);
  float humidity = dht.readHumidity();
  float tempC    = dht.readTemperature();

  if (isnan(humidity) || isnan(tempC)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  Serial.print("Temperature: "); Serial.print(tempC);
  Serial.print(" C   Humidity: "); Serial.print(humidity);
  Serial.println(" %");
}
