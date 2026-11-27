/*
  ============================================================
  PROJECT : Gas / Smoke Sensor (MQ-2, MQ-135 and other MQ sensors)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    MQ sensors change resistance when gas is present.
    MQ-2: LPG, smoke, methane.  MQ-135: air quality / CO2 / NH3.
    MQ-7: carbon monoxide. Same code works for all of them.

  PARTS
    - Arduino UNO
    - MQ-2 module (4 pins: VCC, GND, DO, AO)
    - Buzzer

  WIRING
    MQ VCC  -> 5V
    MQ GND  -> GND
    MQ AO   -> A0
    Buzzer + -> D8   (buzzer - to GND)

  HOW IT WORKS
    1. analogRead gives 0-1023. More gas = higher number.
    2. Above THRESHOLD the buzzer sounds.

  TIPS
    - The heater needs 1-2 minutes to warm up (24 h for best accuracy the first time).
    - Watch the clean-air value in Serial Monitor and set THRESHOLD about 100-150 above it.
    - Values are relative, not exact ppm, unless you calibrate.
  ============================================================
*/

#define GAS_PIN    A0
#define BUZZER_PIN 8
#define THRESHOLD  400

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.println("Warming up gas sensor (60 s)...");
  delay(60000);
}

void loop() {
  int gas = analogRead(GAS_PIN);
  Serial.print("Gas level: ");
  Serial.println(gas);

  digitalWrite(BUZZER_PIN, gas > THRESHOLD ? HIGH : LOW);
  delay(500);
}
