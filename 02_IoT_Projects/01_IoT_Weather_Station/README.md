# IoT Weather Station with Live Web Dashboard

**Level:** Beginner &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

Measures temperature, humidity, "feels like" (heat index) and light level, and shows them on a live dashboard on any phone or laptop in your home WiFi. Also remembers today's min / max. Open it by name: http://weather.local

## Components

- ESP32 dev board
- DHT22 (or DHT11) sensor
- LDR + 10k resistor

## Wiring

| From | To | Note |
|---|---|---|
| DHT22 VCC | 3.3V |  |
| DHT22 DATA | GPIO4 |  |
| DHT22 GND | GND |  |
| LDR | 3.3V and GPIO34 | 10k from GPIO34 to GND |

## Libraries

- DHT sensor library by Adafruit
- WiFi, WebServer, ESPmDNS (ESP32 board package)

## How it works

1. The ESP32 joins your WiFi and starts a web server.
2. The page asks /data every 3 seconds and updates the cards (JSON).
3. mDNS lets you type weather.local instead of the IP address.

## Tips & troubleshooting

- weather.local does not work on some Android phones: use the IP from Serial Monitor.
- Keep the DHT22 away from the ESP32 - the chip warms up a little.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
