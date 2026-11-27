# Ultrasonic Radar System

**Level:** Intermediate

This project has more than one program:

- [`Radar_Arduino/Radar_Arduino.ino`](Radar_Arduino/Radar_Arduino.ino) — Ultrasonic Radar System (Arduino + Processing display) (Arduino UNO / Nano)
- [`Radar_Display/Radar_Display.pde`](Radar_Display/Radar_Display.pde) — PC display, open it in [Processing](https://processing.org) (not the Arduino IDE)

## Ultrasonic Radar System (Arduino + Processing display)

**Board:** Arduino UNO / Nano

### About

A servo sweeps an ultrasonic sensor from 15 to 165 degrees like a real radar. The data goes to the PC, where the Processing sketch (Radar_Display) draws a green radar screen with detected objects in red. A crowd favourite at exhibitions.

### Components

- Arduino UNO
- HC-SR04 ultrasonic sensor
- SG90 servo (glue the sensor on top)
- PC with Processing installed (free: processing.org)

### Wiring

| From | To | Note |
|---|---|---|
| HC-SR04 TRIG | D10 |  |
| HC-SR04 ECHO | D11 |  |
| Servo signal | D9 |  |
| HC-SR04 and servo VCC / GND | 5V / GND |  |

### Libraries

- Servo (built in)

### Setup

1. Upload this sketch. Close the Arduino Serial Monitor (only one program can use the port).
2. Open Radar_Display/Radar_Display.pde in Processing.
3. Set the correct port name in the Processing sketch (COM3, /dev/ttyUSB0...) and press Run.

### How it works

1. For every angle, the Arduino sends "angle,distance." over USB serial.
2. Processing reads these values and draws the radar.

### Tips & troubleshooting

- The radar shows objects up to 40 cm; change MAX_RANGE in both sketches to see farther.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
