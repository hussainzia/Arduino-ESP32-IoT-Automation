# PIR Motion Sensor (HC-SR501)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano / ESP32

## About

Detects body heat movement of people and animals up to ~7 m. Used in security alarms and automatic lights.

## Components

- Arduino UNO
- HC-SR501 PIR sensor
- LED + 220 ohm resistor (or use built-in LED)

## Wiring

| From | To | Note |
|---|---|---|
| PIR VCC | 5V |  |
| PIR OUT | D2 |  |
| PIR GND | GND |  |
| LED | D13 | built-in |

## How it works

OUT goes HIGH when motion is detected. The code prints only when the state changes (motion started / ended).

## Tips & troubleshooting

- Give the sensor 30-60 seconds to warm up after power-on.
- Left potentiometer = sensitivity, right = how long OUT stays HIGH.
- Set the jumper to "H" (repeat trigger) for continuous detection.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
