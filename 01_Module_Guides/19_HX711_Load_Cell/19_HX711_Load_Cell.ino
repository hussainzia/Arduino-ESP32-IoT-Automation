/*
  ============================================================
  PROJECT : Weight Sensor (Load Cell + HX711)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Turns a load cell into a digital scale (grams). Used in
    smart shelves, kitchen scales and inventory systems.

  PARTS
    - Arduino UNO
    - Load cell (1 kg / 5 kg / 10 kg) + HX711 amplifier
    - Known weight for calibration (e.g. 100 g)

  WIRING
    Load cell red   -> HX711 E+
    Load cell black -> HX711 E-
    Load cell white -> HX711 A-
    Load cell green -> HX711 A+
    HX711 DT  -> D3
    HX711 SCK -> D2
    HX711 VCC -> 5V
    HX711 GND -> GND

  LIBRARIES
    - HX711 Arduino Library by Bogdan Necula (bogde)

  HOW IT WORKS
    1. At start-up the scale is "tared" (set to zero) - keep it empty.
    2. Send 't' in Serial Monitor to tare again.
    3. get_units(10) averages 10 readings for a stable value.

  TIPS
    - Calibrate: put a known weight on, then change CALIBRATION until the reading matches.
      If the number is negative, make CALIBRATION negative.
  ============================================================
*/

#include <HX711.h>

#define DT_PIN  3
#define SCK_PIN 2
float CALIBRATION = 420.0;   // change this until the weight is correct

HX711 scale;

void setup() {
  Serial.begin(9600);
  scale.begin(DT_PIN, SCK_PIN);
  scale.set_scale(CALIBRATION);
  Serial.println("Remove all weight... taring");
  delay(2000);
  scale.tare();
  Serial.println("Ready. Send 't' to tare.");
}

void loop() {
  if (Serial.available() && Serial.read() == 't') {
    scale.tare();
    Serial.println("Tared");
  }
  float grams = scale.get_units(10);
  Serial.print("Weight: ");
  Serial.print(grams, 1);
  Serial.println(" g");
  delay(500);
}
