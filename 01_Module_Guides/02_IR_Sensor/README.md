# IR Obstacle / Line Sensor (FC-51, TCRT5000)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

An IR LED shines light and a photodiode checks if it bounces back. Used for line following (facing down) and obstacle detection (facing forward, range 2-30 cm).

## Components

- Arduino UNO
- IR sensor module (FC-51 or TCRT5000)

## Wiring

| From | To | Note |
|---|---|---|
| IR VCC | 5V |  |
| IR GND | GND |  |
| IR OUT | D2 |  |
| LED | D13 | built-in LED, nothing to connect |

## How it works

1. Object / white surface reflects IR -> OUT = LOW.
2. Nothing / black surface            -> OUT = HIGH.
3. The built-in LED turns on when something is detected.

## Tips & troubleshooting

- Turn the blue potentiometer to change the detection distance.
- Sunlight contains IR and can confuse the sensor; test indoors.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
