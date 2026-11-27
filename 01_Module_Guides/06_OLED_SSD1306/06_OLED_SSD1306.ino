/*
  ============================================================
  PROJECT : 0.96" OLED Display (SSD1306, 128x64, I2C)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano / ESP32
  ============================================================
  ABOUT
    Small, sharp display for text, numbers and simple graphics.
    This demo shows text, a counter and a moving progress bar.

  PARTS
    - Arduino UNO
    - SSD1306 OLED 128x64 I2C (4 pins)

  WIRING
    OLED VCC -> 5V   (or 3.3V)
    OLED GND -> GND
    OLED SDA -> A4   (GPIO21 on ESP32)
    OLED SCL -> A5   (GPIO22 on ESP32)

  LIBRARIES
    - Adafruit SSD1306
    - Adafruit GFX Library

  HOW IT WORKS
    1. Draw everything into memory (clearDisplay, print, drawRect...).
    2. display.display() sends it to the screen.

  TIPS
    - Nothing shows? Try address 0x3D instead of 0x3C.
    - The library uses 1 KB of RAM; on UNO keep other big arrays small.
  ============================================================
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
int counter = 0;

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true);
  }
}

void loop() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("OLED Demo");

  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print("Count:");
  display.println(counter);

  int barWidth = map(counter % 100, 0, 99, 0, 124);
  display.drawRect(0, 50, 128, 12, SSD1306_WHITE);
  display.fillRect(2, 52, barWidth, 8, SSD1306_WHITE);

  display.display();
  counter++;
  delay(100);
}
