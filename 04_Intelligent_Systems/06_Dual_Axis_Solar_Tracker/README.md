# Dual-Axis Solar Tracker (panel follows the sun)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Four light sensors find where the light is strongest and two servos turn the solar panel to face it - left/right AND up/down. A tracking panel can produce 30-40 % more energy than a fixed one. At night it returns to face east (sunrise).

## Components

- Arduino UNO
- 4x LDR + 4x 10k resistor
- 2x servo (MG90S recommended)
- Small solar panel (5-6 V) + pan-tilt bracket
- A cross-shaped cardboard divider between the 4 LDRs

## Wiring

| From | To | Note |
|---|---|---|
| LDR top-left | A0 |  |
| LDR top-right | A1 |  |
| LDR bottom-left | A2 |  |
| LDR bottom-right | A3 |  |
| Horizontal servo | D9 |  |
| Vertical servo | D10 |  |
| Solar panel + | A4 through 10k/10k divider | optional: measures panel voltage |

> (each: 5V - LDR - pin - 10k - GND)

## Libraries

- Servo (built in)

## How it works

1. Average top vs bottom -> tilt up/down.
2. Average left vs right -> turn left/right.
3. Moves only if the difference is bigger than TOLERANCE (no shaking).
4. If all sensors are dark for NIGHT_TIME, it parks facing east.

## Tips & troubleshooting

- The cross divider is essential - it creates the shadows that guide the tracker.
- If it turns AWAY from the light, swap the + and - for that axis.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
