# 0.96" OLED Display (SSD1306, 128x64, I2C)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano / ESP32

## About

Small, sharp display for text, numbers and simple graphics. This demo shows text, a counter and a moving progress bar.

## Components

- Arduino UNO
- SSD1306 OLED 128x64 I2C (4 pins)

## Wiring

| From | To | Note |
|---|---|---|
| OLED VCC | 5V | or 3.3V |
| OLED GND | GND |  |
| OLED SDA | A4 | GPIO21 on ESP32 |
| OLED SCL | A5 | GPIO22 on ESP32 |

## Libraries

- Adafruit SSD1306
- Adafruit GFX Library

## How it works

1. Draw everything into memory (clearDisplay, print, drawRect...).
2. display.display() sends it to the screen.

## Tips & troubleshooting

- Nothing shows? Try address 0x3D instead of 0x3C.
- The library uses 1 KB of RAM; on UNO keep other big arrays small.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
