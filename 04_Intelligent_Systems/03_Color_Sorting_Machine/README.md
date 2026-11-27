# Color Sorting Machine (with a simple "learning" step)

**Level:** Advanced &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Sorts colored balls/candies into different cups automatically. Instead of fixed if-else rules, it LEARNS your colors: show it each color once in teach mode, and it then classifies objects by finding the closest learned color (nearest-neighbour - a basic machine-learning idea). Counts each color.

## Components

- Arduino UNO
- TCS3200 color sensor
- 2x SG90 servo (top = feeder, bottom = chute)
- Cardboard / 3D-printed frame, tube for the balls
- Push button (teach mode)

## Wiring

| From | To | Note |
|---|---|---|
| TCS3200 S0 / S1 / S2 / S3 | D4 / D5 / D6 / D7 |  |
| TCS3200 OUT | D8 |  |
| TCS3200 OE | GND |  |
| Top servo (feeder) | D9 |  |
| Bottom servo (chute) | D10 |  |
| Teach button | D2 | other leg to GND |

## Libraries

- Servo, EEPROM (built in)

## How it works

1. Feeder servo takes a ball from the tube to the sensor, then to the drop hole.
2. Sensor reads R, G, B; the closest learned color wins.
3. Chute servo turns to that color's cup; feeder drops the ball. For each color 1..NUM_COLORS: put a ball of that color in the tube, press the button - the feeder brings it under the sensor and stores its RGB. Values are saved in EEPROM, so teach only once.
TEACH MODE (hold button at power-on):

## Tips & troubleshooting

- Feeder angles (LOAD, SENSE, DROP) must match your frame. Test them first.
- Readings drift with room light: cover the sensor area.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
