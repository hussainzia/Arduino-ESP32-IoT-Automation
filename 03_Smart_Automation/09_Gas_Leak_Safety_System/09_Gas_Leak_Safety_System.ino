/*
  ============================================================
  PROJECT : Gas Leak Safety System (alarm + exhaust fan + auto valve shut-off)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Not just an alarm - it ACTS like a real kitchen safety system:
      - Gas detected -> siren + red LED
      - Exhaust fan switches ON to clear the gas
      - A servo turns the (model) gas valve knob to CLOSED
    Green LED = safe. Press RESET after the area is safe.

  PARTS
    - Arduino UNO
    - MQ-2 gas sensor
    - Buzzer, red LED, green LED, 2x 220 ohm
    - Relay + 5-12 V DC fan (exhaust)
    - SG90 servo (valve model), push button

  WIRING
    MQ-2 AO      -> A0
    MQ-2 VCC/GND -> 5V / GND
    Buzzer +     -> D8
    Red LED      -> D7
    Green LED    -> D6
    Fan relay IN -> D5
    Servo        -> D9
    Reset button -> D2   (other leg to GND)

  LIBRARIES
    - Servo (built in)

  HOW IT WORKS
    1. 60 s warm-up, then reads the clean-air level as a baseline.
    2. Reading > baseline + ALARM_RISE -> ALARM state (latched).
    3. Alarm stays until gas is gone AND reset is pressed.

  SAFETY
    - This is a school model. Never rely on it in a real kitchen; use certified detectors.
    - Test with an unlit lighter for 1 second only, in a ventilated room.

  TIPS
    - Increase ALARM_RISE if it triggers too easily.
  ============================================================
*/

#include <Servo.h>

#define GAS_PIN A0
#define BUZZER 8
#define RED_LED 7
#define GREEN_LED 6
#define FAN_PIN 5
#define SERVO_PIN 9
#define RESET_BTN 2
#define FAN_ON  LOW
#define FAN_OFF HIGH

#define ALARM_RISE  150
#define VALVE_OPEN  0
#define VALVE_CLOSED 90

Servo valve;
int baseline = 0;
bool alarm = false;

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  digitalWrite(FAN_PIN, FAN_OFF);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(RESET_BTN, INPUT_PULLUP);
  valve.attach(SERVO_PIN);
  valve.write(VALVE_OPEN);

  Serial.println("Warming up 60 s...");
  for (int i = 0; i < 60; i++) {           // blink green while warming
    digitalWrite(GREEN_LED, i % 2);
    delay(1000);
  }
  long sum = 0;
  for (int i = 0; i < 50; i++) { sum += analogRead(GAS_PIN); delay(20); }
  baseline = sum / 50;
  Serial.print("Baseline: ");
  Serial.println(baseline);
}

void loop() {
  int gas = analogRead(GAS_PIN);
  bool gasPresent = gas > baseline + ALARM_RISE;

  if (gasPresent && !alarm) {
    alarm = true;
    Serial.println("GAS LEAK! Closing valve, fan ON");
    valve.write(VALVE_CLOSED);
    digitalWrite(FAN_PIN, FAN_ON);
  }

  if (alarm) {
    digitalWrite(GREEN_LED, LOW);
    bool b = (millis() / 200) % 2;
    digitalWrite(RED_LED, b);
    if (b) tone(BUZZER, 2200); else tone(BUZZER, 1600);

    if (!gasPresent && digitalRead(RESET_BTN) == LOW) {
      alarm = false;
      noTone(BUZZER);
      digitalWrite(RED_LED, LOW);
      digitalWrite(FAN_PIN, FAN_OFF);
      valve.write(VALVE_OPEN);
      Serial.println("Reset - system safe");
    }
  } else {
    digitalWrite(GREEN_LED, HIGH);
  }

  Serial.print("Gas: "); Serial.println(gas);
  delay(100);
}
