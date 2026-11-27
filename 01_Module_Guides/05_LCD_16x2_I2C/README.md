# 16x2 LCD with I2C backpack

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano / ESP32

## About

The I2C backpack lets a 16x2 LCD work with only 4 wires. Shows text and a running seconds counter.

## Components

- Arduino UNO
- 16x2 LCD with I2C module (PCF8574)

## Wiring

| From | To | Note |
|---|---|---|
| LCD VCC | 5V |  |
| LCD GND | GND |  |
| LCD SDA | A4 | GPIO21 on ESP32 |
| LCD SCL | A5 | GPIO22 on ESP32 |

## Libraries

- LiquidCrystal I2C by Frank de Brabander

## How it works

1. lcd.setCursor(column, row) - columns 0-15, rows 0-1.
2. lcd.print() writes text at the cursor.

## Tips & troubleshooting

- Blank screen or only boxes? Turn the blue contrast potentiometer on the back.
- Nothing at all? Your address may be 0x3F instead of 0x27.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
