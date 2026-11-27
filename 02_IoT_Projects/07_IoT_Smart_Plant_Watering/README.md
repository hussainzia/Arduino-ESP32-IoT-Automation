# IoT Smart Plant Watering System with Dashboard

**Level:** Intermediate &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

Waters your plant automatically when the soil gets dry, and gives you a phone dashboard: moisture gauge, pump status, AUTO / MANUAL mode, a "Water now" button, an adjustable dry threshold and a count of how many times it watered today.

## Components

- ESP32 dev board
- Capacitive soil moisture sensor v1.2
- 5V relay module + mini DC water pump + tube + water bottle
- Separate 5 V supply / battery for the pump

## Wiring

| From | To | Note |
|---|---|---|
| Soil AO | GPIO34 |  |
| Soil VCC | 3.3V |  |
| Relay IN | GPIO26 |  |
| Relay VCC / GND | VIN / GND |  |
| Relay COM | pump supply +, | Relay NO -> pump +,  pump - -> supply - |

## Libraries

- WiFi, WebServer (ESP32 board package)

## How it works

1. Reads moisture every 2 s and converts it to 0-100 %.
2. AUTO: if moisture < threshold, pump runs for PUMP_TIME, then waits SOAK_TIME so the water can spread before checking again (prevents flooding).
3. Dashboard at the IP shown in Serial Monitor.

## Tips & troubleshooting

- Calibrate SOIL_DRY (sensor in air) and SOIL_WET (sensor in water).
- Keep the pump below the water level, and the electronics away from water.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
