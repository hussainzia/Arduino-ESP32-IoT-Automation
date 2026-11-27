# IoT Water Tank Level Monitor + Automatic Pump

**Level:** Intermediate &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

An ultrasonic sensor on the tank lid measures the water level. The pump starts automatically when the tank is low and stops when it is full - no more overflowing tanks. A web page shows an animated tank with the level in %.

## Components

- ESP32 dev board
- HC-SR04 (or waterproof JSN-SR04T) ultrasonic sensor
- Relay module + pump (low-voltage DC pump for the model)
- 1k + 2k resistors

## Wiring

| From | To | Note |
|---|---|---|
| HC-SR04 TRIG | GPIO19 |  |
| HC-SR04 ECHO | 1k -> GPIO18 -> 2k -> GND | 5 V to 3.3 V divider |
| HC-SR04 VCC | VIN | 5V |
| Relay IN | GPIO26 |  |
| Relay VCC / GND | VIN / GND |  |

## Libraries

- WiFi, WebServer (ESP32 board package)

## How it works

1. level % = (TANK_HEIGHT - distance) / (TANK_HEIGHT - FULL_GAP) * 100
2. Hysteresis: pump ON below PUMP_ON_LEVEL, OFF above PUMP_OFF_LEVEL. The gap stops the pump from switching on/off every second.
3. Dry-run safety: if the pump runs MAX_PUMP_TIME without the level rising, it stops (well or source may be empty).

## ⚠️ Safety

- Use low-voltage pumps for school models. Mains pumps need an electrician.

## Tips & troubleshooting

- TANK_HEIGHT = distance from the sensor to the tank bottom (cm).
- FULL_GAP = distance from the sensor to the water when full (sensor needs ~5 cm minimum).

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
