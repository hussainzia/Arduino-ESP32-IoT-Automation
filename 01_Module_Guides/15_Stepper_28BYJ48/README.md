# Stepper Motor 28BYJ-48 with ULN2003 driver

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

A stepper motor moves in exact small steps, so you can turn it a precise angle without a sensor. 2048 steps = 1 full turn. Used in clocks, curtain openers, camera sliders, 3D printers.

## Components

- Arduino UNO
- 28BYJ-48 5V stepper motor
- ULN2003 driver board

## Wiring

| From | To | Note |
|---|---|---|
| ULN2003 IN1 | D8 |  |
| ULN2003 IN2 | D9 |  |
| ULN2003 IN3 | D10 |  |
| ULN2003 IN4 | D11 |  |
| ULN2003 + | 5V | external 5 V is better |
| ULN2003 - | GND |  |

## Libraries

- Stepper (built into Arduino IDE)

## How it works

One full turn clockwise, pause, half turn back, pause.

## Tips & troubleshooting

- The pin order in the code is 8, 10, 9, 11 on purpose (coil sequence).
- Max useful speed is about 15 RPM for this motor.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
