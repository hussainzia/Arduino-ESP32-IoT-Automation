/*
  ============================================================
  PROJECT : Automatic Plant Watering System with LCD
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Checks soil moisture and waters the plant only when needed.
    The LCD shows moisture %, pump status and how many times it
    watered. Waits after watering so water can soak in.
    (WiFi / phone version: 02_IoT_Projects -> 07.)

  PARTS
    - Arduino UNO
    - Soil moisture sensor (capacitive recommended)
    - 5V relay module + mini DC pump + tube
    - 16x2 I2C LCD
    - Separate battery / 5 V supply for the pump

  WIRING
    Soil AO   -> A0
    Soil VCC  -> 5V
    Relay IN  -> D7
    LCD SDA   -> A4
    LCD SCL   -> A5
    Relay COM -> pump supply +,  Relay NO -> pump +

  LIBRARIES
    - LiquidCrystal I2C by Frank de Brabander

  HOW IT WORKS
    1. Moisture below DRY_PERCENT -> pump ON for PUMP_TIME.
    2. Then waits SOAK_TIME before checking again (no flooding).

  TIPS
    - Calibrate SOIL_DRY and SOIL_WET with module guide 11.
    - Put a water level float switch in the bottle to stop the pump when empty (advanced).
  ============================================================
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SOIL_PIN  A0
#define PUMP_PIN  7
#define PUMP_ON   LOW
#define PUMP_OFF  HIGH
#define SOIL_DRY  850
#define SOIL_WET  400
#define DRY_PERCENT 35
#define PUMP_TIME 3000UL
#define SOAK_TIME 30000UL

LiquidCrystal_I2C lcd(0x27, 16, 2);
int waterCount = 0;
unsigned long soakUntil = 0;

void setup() {
  digitalWrite(PUMP_PIN, PUMP_OFF);
  pinMode(PUMP_PIN, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.print("Plant Watering");
  delay(1500);
}

void loop() {
  int moisture = constrain(map(analogRead(SOIL_PIN), SOIL_DRY, SOIL_WET, 0, 100), 0, 100);

  lcd.setCursor(0, 0);
  lcd.print("Soil: ");
  lcd.print(moisture);
  lcd.print("%  ");
  lcd.print(moisture < DRY_PERCENT ? "DRY " : "OK  ");

  if (moisture < DRY_PERCENT && millis() > soakUntil) {
    lcd.setCursor(0, 1);
    lcd.print("Watering...     ");
    digitalWrite(PUMP_PIN, PUMP_ON);
    delay(PUMP_TIME);
    digitalWrite(PUMP_PIN, PUMP_OFF);
    waterCount++;
    soakUntil = millis() + SOAK_TIME;
  }

  lcd.setCursor(0, 1);
  lcd.print("Watered: ");
  lcd.print(waterCount);
  lcd.print("x     ");
  delay(1000);
}
