# Analog Joystick Module (KY-023)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Two potentiometers (X and Y) plus a push button. Prints position and direction - the base for joystick- controlled cars and robotic arms.

## Components

- Arduino UNO
- KY-023 joystick module

## Wiring

| From | To | Note |
|---|---|---|
| Joystick GND | GND |  |
| Joystick +5V | 5V |  |
| Joystick VRx | A0 |  |
| Joystick VRy | A1 |  |
| Joystick SW | D2 |  |

## How it works

1. Center position reads about 512 on both axes.
2. A dead zone around the center ignores small shakes.
3. SW is LOW when the stick is pressed (internal pull-up).

## Tips & troubleshooting

- If directions are swapped, exchange the X/Y pins or the UP/DOWN labels.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
