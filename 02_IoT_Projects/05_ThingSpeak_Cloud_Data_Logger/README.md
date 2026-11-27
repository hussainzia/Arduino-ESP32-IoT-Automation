# Cloud Data Logger with ThingSpeak (graphs online)

**Level:** Beginner &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

Uploads temperature, humidity and soil moisture to the free ThingSpeak cloud every 20 seconds. ThingSpeak draws graphs automatically and you can share them, embed them, or download the data as Excel/CSV for your project report.

## Components

- ESP32 dev board
- DHT22 (or DHT11)
- Soil moisture sensor (capacitive recommended)

## Wiring

| From | To | Note |
|---|---|---|
| DHT DATA | GPIO4 |  |
| DHT VCC | 3.3V |  |
| Soil AO | GPIO34 |  |
| Soil VCC | 3.3V |  |
| All GND | GND |  |

## Libraries

- DHT sensor library by Adafruit
- WiFi, HTTPClient (ESP32 board package)

## Setup

1. Free account at thingspeak.com -> New Channel.
2. Enable Field 1 (Temperature), Field 2 (Humidity), Field 3 (Soil %).
3. API Keys tab -> copy the WRITE API KEY below.

## How it works

The ESP32 opens a web address like http://api.thingspeak.com/update?api_key=KEY&field1=25.3&field2=60&field3=45 ThingSpeak stores the numbers with the time.

## Tips & troubleshooting

- Free accounts accept one update every 15 seconds - don't go faster.
- Calibrate SOIL_DRY / SOIL_WET with the soil module guide.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
