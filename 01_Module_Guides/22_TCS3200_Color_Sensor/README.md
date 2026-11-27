# Color Sensor (TCS3200 / TCS230)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Detects the color of an object placed in front of it. Prints raw R/G/B values and a color name. Base for color sorting machines.

## Components

- Arduino UNO
- TCS3200 color sensor module

## Wiring

| From | To | Note |
|---|---|---|
| TCS3200 S0 | D4 |  |
| TCS3200 S1 | D5 |  |
| TCS3200 S2 | D6 |  |
| TCS3200 S3 | D7 |  |
| TCS3200 OUT | D8 |  |
| TCS3200 VCC | 5V |  |
| TCS3200 GND | GND |  |
| TCS3200 OE | GND |  |

## How it works

1. S2/S3 choose which color filter (red, green, blue) is active.
2. OUT gives a square wave. pulseIn measures it:
   `SMALLER number = MORE of that color.`
3. The smallest of R, G, B decides the color.

## Tips & troubleshooting

- Keep the object 1-2 cm away and block outside light (a black tube helps a lot).
- Note the values for your real objects and adjust detectColor().

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
