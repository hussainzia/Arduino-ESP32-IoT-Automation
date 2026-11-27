/*
  ============================================================
  PROJECT : GPS Module (NEO-6M) - latitude, longitude, speed
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Gets your position from satellites and prints a Google Maps
    link. Used in vehicle trackers and safety devices.

  PARTS
    - Arduino UNO
    - NEO-6M GPS module with antenna

  WIRING
    GPS VCC -> 5V
    GPS GND -> GND
    GPS TX  -> D4   (Arduino receives)
    GPS RX  -> D3

  LIBRARIES
    - TinyGPSPlus by Mikal Hart
    - SoftwareSerial (built in)

  HOW IT WORKS
    The GPS sends text sentences (NMEA). TinyGPSPlus decodes
    them into numbers.

  TIPS
    - First fix needs 1-5 minutes OUTSIDE or next to a window. The module LED blinks once it has a fix.
    - "Satellites: 0" indoors is normal.
  ============================================================
*/

#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>

SoftwareSerial gpsSerial(4, 3);   // RX, TX
TinyGPSPlus gps;
unsigned long lastPrint = 0;

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(9600);
  Serial.println("Waiting for GPS fix...");
}

void loop() {
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  if (millis() - lastPrint > 2000) {
    lastPrint = millis();
    Serial.print("Satellites: ");
    Serial.println(gps.satellites.value());

    if (gps.location.isValid()) {
      Serial.print("Lat: ");   Serial.print(gps.location.lat(), 6);
      Serial.print("  Lng: "); Serial.print(gps.location.lng(), 6);
      Serial.print("  Speed: "); Serial.print(gps.speed.kmph());
      Serial.println(" km/h");
      Serial.print("Map: https://maps.google.com/?q=");
      Serial.print(gps.location.lat(), 6);
      Serial.print(",");
      Serial.println(gps.location.lng(), 6);
    } else {
      Serial.println("No fix yet");
    }
  }
}
