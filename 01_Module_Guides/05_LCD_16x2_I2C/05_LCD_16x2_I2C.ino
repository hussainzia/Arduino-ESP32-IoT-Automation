/*
  ============================================================
  PROJECT : 16x2 LCD with I2C backpack
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano / ESP32
  ============================================================
  ABOUT
    The I2C backpack lets a 16x2 LCD work with only 4 wires.
    Shows text and a running seconds counter.

  PARTS
    - Arduino UNO
    - 16x2 LCD with I2C module (PCF8574)

  WIRING
    LCD VCC -> 5V
    LCD GND -> GND
    LCD SDA -> A4   (GPIO21 on ESP32)
    LCD SCL -> A5   (GPIO22 on ESP32)

  LIBRARIES
    - LiquidCrystal I2C by Frank de Brabander

  HOW IT WORKS
    1. lcd.setCursor(column, row) - columns 0-15, rows 0-1.
    2. lcd.print() writes text at the cursor.

  TIPS
    - Blank screen or only boxes? Turn the blue contrast potentiometer on the back.
    - Nothing at all? Your address may be 0x3F instead of 0x27.
  ============================================================
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // address, columns, rows

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Hello Students!");
}

void loop() {
  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(millis() / 1000);
  lcd.print(" s   ");
  delay(500);
}
