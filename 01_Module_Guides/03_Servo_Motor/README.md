# Servo Motor (SG90 / MG996R) - sweep and knob control

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

A servo turns to an exact angle (0-180 degrees). This sketch has two modes: automatic sweep, or follow a potentiometer.

## Components

- Arduino UNO
- SG90 servo
- 10k potentiometer (optional, for knob mode)

## Wiring

| From | To | Note |
|---|---|---|
| Servo orange (signal) | D9 |  |
| Servo red (+) | 5V | use external 5 V for big servos |
| Servo brown (-) | GND |  |
| Pot middle pin | A0 | outer pins to 5V and GND |

## Libraries

- Servo (built into Arduino IDE)

## How it works

1. Set KNOB_MODE to false for sweep, true for knob control.
2. servo.write(angle) moves the servo to that angle.

## Tips & troubleshooting

- Shaking servo = weak power. Add a 470uF capacitor across 5V/GND.
- MG996R draws up to 2 A: never power it from the Arduino 5V pin.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
