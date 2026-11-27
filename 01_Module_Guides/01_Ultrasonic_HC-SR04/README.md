# Ultrasonic Distance Sensor (HC-SR04)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

The HC-SR04 sends a 40 kHz sound pulse and listens for the echo. The time until the echo returns tells us the distance. Range: 2 cm to about 400 cm.

## Components

- Arduino UNO
- HC-SR04 ultrasonic sensor

## Wiring

| From | To | Note |
|---|---|---|
| HC-SR04 VCC | 5V |  |
| HC-SR04 TRIG | D9 |  |
| HC-SR04 ECHO | D10 |  |
| HC-SR04 GND | GND |  |

## How it works

1. TRIG goes HIGH for 10 microseconds to send the pulse.
2. pulseIn() measures how long ECHO stays HIGH.
3. distance (cm) = time (us) / 58   (sound travels there and back)

## Tips & troubleshooting

- Readings of 0 or 999 mean no echo: object too far or too soft (cloth absorbs sound).
- With ESP32 (3.3 V) put a voltage divider on ECHO (1k + 2k).

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
