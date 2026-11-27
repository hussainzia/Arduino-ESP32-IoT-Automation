# RGB LED Strip / Ring (WS2812B NeoPixel)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano / ESP32

## About

Every LED can show any color, controlled by a single wire. Demo: color wipe, rainbow and a "scanner" light.

## Components

- Arduino UNO
- WS2812B strip or ring (8-60 LEDs)
- 330 ohm resistor, 1000uF capacitor (recommended)

## Wiring

| From | To | Note |
|---|---|---|
| Strip DIN | D6 | through 330 ohm resistor |
| Strip 5V | 5V | external 5 V for more than ~15 LEDs |
| Strip GND | GND |  |

## Libraries

- Adafruit NeoPixel

## How it works

setPixelColor(i, color) sets LED number i, show() updates the strip.

## Tips & troubleshooting

- Each LED can use 60 mA at full white. 30 LEDs = 1.8 A! Keep brightness low.
- Change NUM_LEDS to match your strip.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
