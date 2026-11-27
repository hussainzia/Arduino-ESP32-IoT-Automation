# Blynk IoT Home Automation (control from anywhere)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

Control 4 relays and watch temperature / humidity from the Blynk app - from anywhere in the world, not only home WiFi.

## Components

- ESP32 dev board
- 4-channel relay module
- DHT11 or DHT22

## Wiring

| From | To | Note |
|---|---|---|
| Relay IN1 | GPIO23 |  |
| Relay IN2 | GPIO22 |  |
| Relay IN3 | GPIO21 |  |
| Relay IN4 | GPIO19 |  |
| DHT DATA | GPIO4 |  |
| Relay VCC | VIN, | DHT VCC -> 3.3V,  all GND together |

## Libraries

- Blynk by Volodymyr Shymanskyy (version 1.x)
- DHT sensor library by Adafruit

## Setup

1. Create a free account at blynk.cloud and make a new Template (hardware ESP32, WiFi).
2. Datastreams: V0-V3 = Integer 0-1 (switches), V4 = Double (temp), V5 = Double (humidity).
3. Web dashboard / phone app: add 4 Switch widgets (V0-V3) and 2 Gauges (V4, V5).
4. Add a Device from the template, copy the 3 lines (TEMPLATE_ID, TEMPLATE_NAME, AUTH_TOKEN) below.

## How it works

- BLYNK_WRITE(Vx) runs when you press a switch in the app.
- A BlynkTimer sends sensor values every 5 s.
- BLYNK_CONNECTED syncs switches after reconnecting.

## Tips & troubleshooting

- The 3 #define BLYNK lines MUST be above #include <BlynkSimpleEsp32.h>.
- Never call delay() in loop() with Blynk - use the timer.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
