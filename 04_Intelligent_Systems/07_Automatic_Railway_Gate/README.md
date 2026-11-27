# Automatic Railway Crossing Gate (works in both directions)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Prevents accidents at unmanned railway crossings. Sensors on both sides detect an approaching train from EITHER direction: red lights flash, the bell rings, the gates close. When the train has passed the far sensor, the gates open again.

## Components

- Arduino UNO
- 2x IR obstacle sensor (one on each side of the crossing)
- 2x SG90 servo (gates on both sides of the road)
- 2x red LED + 220 ohm, buzzer
- Toy train or a moving cardboard "train"

## Wiring

| From | To | Note |
|---|---|---|
| Sensor A (left side) | D2 |  |
| Sensor B (right side) | D3 |  |
| Gate servo 1 | D9 |  |
| Gate servo 2 | D10 |  |
| Red LED 1 | D5 |  |
| Red LED 2 | D6 |  |
| Buzzer + | D8 |  |

## Libraries

- Servo (built in)

## How it works

State machine: OPEN    -> sensor A or B sees the train -> CLOSING (remember which side) CLOSED  -> wait for the OTHER sensor to see and then lose the train then wait CLEAR_TIME -> OPEN This works whichever way the train comes from.

## Tips & troubleshooting

- Put the sensors far enough from the road that gates close before the train arrives.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
