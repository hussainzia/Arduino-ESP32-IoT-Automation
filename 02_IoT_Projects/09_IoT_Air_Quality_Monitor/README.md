# IoT Air Quality Monitor (OLED + live web graph)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

Monitors air quality with an MQ-135 gas sensor. An OLED shows the level and a color-coded status; an RGB LED glows green / yellow / red; a web page draws a live graph of the last 2 minutes. Good for classrooms, kitchens and garages.

## Components

- ESP32 dev board
- MQ-135 air quality sensor module
- SSD1306 OLED 128x64 (I2C)
- RGB LED (common cathode) + 3x 220 ohm
- 10k + 20k resistors (voltage divider)

## Wiring

| From | To | Note |
|---|---|---|
| MQ-135 VCC | VIN (5V) | heater needs 5 V |
| MQ-135 AO | 10k -> GPIO34 -> 20k -> GND | divider: 5 V -> 3.3 V |
| OLED SDA | GPIO21 |  |
| OLED SCL | GPIO22 |  |
| OLED VCC | 3.3V |  |
| RGB red | GPIO25 |  |
| RGB green | GPIO26 |  |
| RGB blue | GPIO27 |  |
| All GND | GND |  |

## Libraries

- Adafruit SSD1306, Adafruit GFX
- WiFi, WebServer (ESP32 board package)

## How it works

1. Reading is shown as an Air Quality Index from 0-500 (relative).
2. Below GOOD_LIMIT = Good, below POOR_LIMIT = Moderate, above = Poor.
3. The page fetches the last 60 readings and draws them on a canvas.

## Tips & troubleshooting

- Warm up 2-3 minutes. Note the clean-air value, then set GOOD_LIMIT a bit above it.
- Test with a lighter (unlit gas) or hand sanitizer (alcohol) near the sensor.
- The value is relative - it is not a calibrated ppm meter.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
