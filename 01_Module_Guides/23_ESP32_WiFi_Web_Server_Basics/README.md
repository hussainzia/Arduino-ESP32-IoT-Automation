# ESP32 WiFi Basics - control an LED from your phone

**Level:** Beginner &nbsp;|&nbsp; **Board:** ESP32 Dev Module (DOIT ESP32 DEVKIT V1)

## About

Your first IoT project. The ESP32 joins your WiFi and shows a web page with ON / OFF buttons for an LED. Every IoT project in this repo builds on this idea.

## Components

- ESP32 dev board
- LED + 220 ohm resistor (or use the built-in LED on GPIO2)

## Wiring

| From | To | Note |
|---|---|---|
| LED + (long leg) | GPIO2 | through 220 ohm |
| LED - | GND |  |

## Libraries

- WiFi, WebServer (included with the ESP32 board package)

## Setup

1. Arduino IDE -> File -> Preferences -> Additional boards manager URLs:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. Tools -> Board -> Boards Manager -> install "esp32" by Espressif.
3. Select board "ESP32 Dev Module".
4. Put your WiFi name and password below.

## How it works

1. Upload, open Serial Monitor at 115200 baud.
2. It prints an IP address like 192.168.1.50.
3. Open that address in a browser on the same WiFi.

## Tips & troubleshooting

- ESP32 only supports 2.4 GHz WiFi, not 5 GHz.
- Upload stuck at "Connecting...."? Hold the BOOT button until it starts.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
