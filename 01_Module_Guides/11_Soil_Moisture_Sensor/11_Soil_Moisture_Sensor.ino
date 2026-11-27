/*
  ============================================================
  PROJECT : Soil Moisture Sensor (resistive or capacitive)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Measures how wet the soil is and shows it as 0-100 %.
    Capacitive v1.2/v2.0 sensors last much longer than the
    fork-shaped resistive ones (which rust).

  PARTS
    - Arduino UNO
    - Soil moisture sensor

  WIRING
    Sensor VCC -> 5V
    Sensor GND -> GND
    Sensor AO  -> A0

  HOW IT WORKS
    Dry soil gives a HIGH reading, wet soil a LOW reading.
    map() converts the reading into a percentage using the
    DRY_VALUE and WET_VALUE calibration numbers.

  TIPS
    - Calibrate: note the reading in dry air (DRY_VALUE) and in a glass of water (WET_VALUE).
    - Do not put the electronics part in water, only the probe.
  ============================================================
*/

#define SOIL_PIN  A0
#define DRY_VALUE 850     // reading in dry air
#define WET_VALUE 400     // reading in water

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  int percent = map(raw, DRY_VALUE, WET_VALUE, 0, 100);
  percent = constrain(percent, 0, 100);

  Serial.print("Raw: "); Serial.print(raw);
  Serial.print("   Moisture: "); Serial.print(percent);
  Serial.print(" %  -> ");
  if (percent < 30)      Serial.println("DRY - water the plant!");
  else if (percent < 70) Serial.println("OK");
  else                   Serial.println("WET");
  delay(1000);
}
