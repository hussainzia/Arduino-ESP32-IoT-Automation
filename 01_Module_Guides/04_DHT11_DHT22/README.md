# Temperature & Humidity Sensor (DHT11 / DHT22)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano / ESP32

## About

Reads air temperature (C) and relative humidity (%). DHT11: cheap, 0-50 C, +-2 C.  DHT22: better, -40-80 C, +-0.5 C.

## Components

- Arduino UNO
- DHT11 or DHT22 (module with 3 pins)

## Wiring

| From | To | Note |
|---|---|---|
| DHT VCC | 5V | 3.3V on ESP32 |
| DHT DATA | D2 |  |
| DHT GND | GND |  |

## Libraries

- DHT sensor library by Adafruit (also installs Adafruit Unified Sensor)

## How it works

1. Change DHTTYPE to DHT11 or DHT22.
2. The sensor is slow: read it at most once every 2 seconds.

## Tips & troubleshooting

- "Failed to read" means wrong pin, wrong DHTTYPE or a bare sensor without a 10k pull-up resistor.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
