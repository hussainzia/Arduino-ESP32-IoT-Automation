/*
  ============================================================
  PROJECT : Water Level Indicator & Automatic Pump Controller
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Shows the tank level as % and a bar graph on the LCD and
    controls the pump automatically: ON when low, OFF when full.
    Beeps when the tank becomes full. (WiFi version: 02_IoT_Projects -> 10.)

  PARTS
    - Arduino UNO
    - HC-SR04 ultrasonic sensor (on the tank lid, facing down)
    - 16x2 I2C LCD
    - Relay module + pump, buzzer

  WIRING
    HC-SR04 TRIG -> D9
    HC-SR04 ECHO -> D10
    Relay IN     -> D7
    Buzzer +     -> D8
    LCD SDA/SCL  -> A4 / A5

  LIBRARIES
    - LiquidCrystal I2C by Frank de Brabander

  HOW IT WORKS
    - Hysteresis: ON below LOW_LEVEL %, OFF above HIGH_LEVEL %.
    - LCD row 2 draws a 16-block bar graph.

  TIPS
    - Set TANK_HEIGHT and FULL_GAP for your tank (see 02_IoT_Projects -> 10 notes).
  ============================================================
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG 9
#define ECHO 10
#define PUMP_PIN 7
#define BUZZER 8
#define PUMP_ON  LOW
#define PUMP_OFF HIGH

#define TANK_HEIGHT 30     // cm (sensor to bottom)
#define FULL_GAP    5      // cm (sensor to water when full)
#define LOW_LEVEL   25     // %
#define HIGH_LEVEL  90     // %

LiquidCrystal_I2C lcd(0x27, 16, 2);
bool pumpOn = false;

void setup() {
  digitalWrite(PUMP_PIN, PUMP_OFF);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  lcd.init();
  lcd.backlight();
}

void loop() {
  long d = readDistanceCM();
  if (d >= 999) { delay(500); return; }
  int level = constrain((int)((TANK_HEIGHT - d) * 100L / (TANK_HEIGHT - FULL_GAP)), 0, 100);

  if (!pumpOn && level <= LOW_LEVEL) {
    pumpOn = true;
  } else if (pumpOn && level >= HIGH_LEVEL) {
    pumpOn = false;
    for (int i = 0; i < 3; i++) { tone(BUZZER, 1800, 200); delay(300); }
  }
  digitalWrite(PUMP_PIN, pumpOn ? PUMP_ON : PUMP_OFF);

  lcd.setCursor(0, 0);
  lcd.print("Level:");
  lcd.print(level);
  lcd.print("% ");
  lcd.print(pumpOn ? "PUMP ON " : "PUMP OFF");

  lcd.setCursor(0, 1);
  int blocks = level * 16 / 100;
  for (int i = 0; i < 16; i++) lcd.write(i < blocks ? 255 : ' ');   // 255 = full block
  delay(1000);
}

long readDistanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000UL);
  if (duration == 0) return 999;
  return duration / 58;
}
