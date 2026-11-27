# Automatic Plant Watering System with LCD

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Checks soil moisture and waters the plant only when needed. The LCD shows moisture %, pump status and how many times it watered. Waits after watering so water can soak in. (WiFi / phone version: 02_IoT_Projects -> 07.)

## Components

- Arduino UNO
- Soil moisture sensor (capacitive recommended)
- 5V relay module + mini DC pump + tube
- 16x2 I2C LCD
- Separate battery / 5 V supply for the pump

## Wiring

| From | To | Note |
|---|---|---|
| Soil AO | A0 |  |
| Soil VCC | 5V |  |
| Relay IN | D7 |  |
| LCD SDA | A4 |  |
| LCD SCL | A5 |  |
| Relay COM | pump supply +, | Relay NO -> pump + |

## Libraries

- LiquidCrystal I2C by Frank de Brabander

## How it works

1. Moisture below DRY_PERCENT -> pump ON for PUMP_TIME.
2. Then waits SOAK_TIME before checking again (no flooding).

## Tips & troubleshooting

- Calibrate SOIL_DRY and SOIL_WET with module guide 11.
- Put a water level float switch in the bottle to stop the pump when empty (advanced).

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
