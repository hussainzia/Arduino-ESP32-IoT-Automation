# Density-Based Smart Traffic Light (4-way junction)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Normal traffic lights give every road the same green time, even when a road is empty. This junction measures traffic:

- Heavy queue on a road -> longer green (12 s)
- Light traffic         -> normal green (5 s)
- No car waiting at all -> that road is skipped
It also stops one busy road from blocking the others forever.

## Components

- Arduino UNO
- 12 LEDs (4x red, 4x yellow, 4x green) + 12x 220 ohm (or 4 ready-made traffic light modules)
- 8 IR obstacle sensors (2 per road)
- Cardboard junction model with toy cars

## Wiring

| From | To | Note |
|---|---|---|
| Road 1 R / Y / G | D2 / D3 / D4 |  |
| Road 2 R / Y / G | D5 / D6 / D7 |  |
| Road 3 R / Y / G | D8 / D9 / D10 |  |
| Road 4 R / Y / G | D11 / D12 / D13 |  |
| Road 1 sensors: near stop line | A0, far back (queue) -> A4 |  |
| Road 2 sensors: near | A1, far -> A5 |  |
| Road 3 sensors: near | D0*, far -> D1* |  |
| Road 4 sensors: near | A2, far -> A3 |  |

> (* see TIPS)

## How it works

- "near" sensor = at least one car waiting.
- "far" sensor  = long queue (heavy traffic).
- Roads are served in turn (1-2-3-4) so nobody waits forever, but the green time depends on that road's density.

## Tips & troubleshooting

- D0/D1 are the USB serial pins: unplug those two sensors while uploading. If you prefer, use only one sensor (near) on road 3 and set ROAD3_FAR_PIN to -1.
- IR sensor output is LOW when a car is in front of it.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
