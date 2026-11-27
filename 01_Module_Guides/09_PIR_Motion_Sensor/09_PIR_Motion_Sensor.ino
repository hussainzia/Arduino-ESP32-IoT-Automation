/*
  ============================================================
  PROJECT : PIR Motion Sensor (HC-SR501)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano / ESP32
  ============================================================
  ABOUT
    Detects body heat movement of people and animals up to ~7 m.
    Used in security alarms and automatic lights.

  PARTS
    - Arduino UNO
    - HC-SR501 PIR sensor
    - LED + 220 ohm resistor (or use built-in LED)

  WIRING
    PIR VCC -> 5V
    PIR OUT -> D2
    PIR GND -> GND
    LED     -> D13   (built-in)

  HOW IT WORKS
    OUT goes HIGH when motion is detected. The code prints only
    when the state changes (motion started / ended).

  TIPS
    - Give the sensor 30-60 seconds to warm up after power-on.
    - Left potentiometer = sensitivity, right = how long OUT stays HIGH.
    - Set the jumper to "H" (repeat trigger) for continuous detection.
  ============================================================
*/

#define PIR_PIN 2
#define LED_PIN 13

int lastState = LOW;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Warming up PIR...");
  delay(30000);
  Serial.println("Ready");
}

void loop() {
  int state = digitalRead(PIR_PIN);
  digitalWrite(LED_PIN, state);

  if (state != lastState) {
    Serial.println(state == HIGH ? "Motion detected!" : "Motion ended");
    lastState = state;
  }
  delay(50);
}
