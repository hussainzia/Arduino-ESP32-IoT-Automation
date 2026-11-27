/*
  ============================================================
  PROJECT : Relay Module - switch lamps, pumps, fans
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano / ESP32
  ============================================================
  ABOUT
    A relay is an electric switch controlled by the Arduino.
    It lets a 5 V pin switch a separate high-power circuit
    (DC pump, 12 V fan, lamp). Type "1" or "0" in Serial Monitor.

  PARTS
    - Arduino UNO
    - 1-channel 5V relay module
    - Load to switch (e.g. 5-12 V DC pump with its own battery)

  WIRING
    Relay VCC -> 5V
    Relay GND -> GND
    Relay IN  -> D7
    Relay COM -> Battery +   (load side)
    Relay NO  -> Load +      (load - goes to battery -)

  HOW IT WORKS
    1. Send '1' = ON, '0' = OFF from Serial Monitor (9600, any line ending).
    2. Without input it toggles every 3 seconds as a demo.

  SAFETY
    - Students: use low-voltage DC loads only. 220 V mains can kill;
      only work with mains under an experienced adult's supervision.

  TIPS
    - Many relay boards are "active LOW" (LOW = ON). If yours works backwards, swap RELAY_ON / RELAY_OFF.
    - NO = normally open (off until relay clicks). NC = normally closed.
  ============================================================
*/

#define RELAY_PIN 7
#define RELAY_ON  LOW      // most boards are active LOW
#define RELAY_OFF HIGH

bool relayState = false;
unsigned long lastToggle = 0;
bool demoMode = true;

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  Serial.println("Send 1 = ON, 0 = OFF");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == '1') { setRelay(true);  demoMode = false; }
    if (c == '0') { setRelay(false); demoMode = false; }
  }

  if (demoMode && millis() - lastToggle > 3000) {
    lastToggle = millis();
    setRelay(!relayState);
  }
}

void setRelay(bool on) {
  relayState = on;
  digitalWrite(RELAY_PIN, on ? RELAY_ON : RELAY_OFF);
  Serial.println(on ? "Relay ON" : "Relay OFF");
}
