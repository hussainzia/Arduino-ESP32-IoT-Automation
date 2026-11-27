# Double Clap Switch (clap clap -> light on/off)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Clap twice to switch a light ON, twice again for OFF. Needing TWO claps within a short window stops false triggers from a single loud noise (door slam, cough).

## Components

- Arduino UNO
- Sound sensor module (KY-038 / LM393 with DO pin)
- Relay module + lamp (low-voltage LED lamp for testing) or LED

## Wiring

| From | To | Note |
|---|---|---|
| Sound DO | D2 |  |
| Sound VCC | 5V, | GND -> GND |
| Relay IN | D7 |  |
| LED | D13 | built-in, mirrors the relay |

## How it works

1. A clap makes DO go HIGH for a moment.
2. The first clap starts a timer. A second clap between 150 ms and 800 ms later toggles the light.
3. Claps too close together (one echo) are ignored.

## Tips & troubleshooting

- Turn the module's potentiometer until its LED is just OFF in a quiet room, and flashes when you clap.
- Some modules give LOW on sound: change SOUND_ACTIVE to LOW.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
