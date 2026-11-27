# Soil Moisture Sensor (resistive or capacitive)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Measures how wet the soil is and shows it as 0-100 %. Capacitive v1.2/v2.0 sensors last much longer than the fork-shaped resistive ones (which rust).

## Components

- Arduino UNO
- Soil moisture sensor

## Wiring

| From | To | Note |
|---|---|---|
| Sensor VCC | 5V |  |
| Sensor GND | GND |  |
| Sensor AO | A0 |  |

## How it works

Dry soil gives a HIGH reading, wet soil a LOW reading. map() converts the reading into a percentage using the DRY_VALUE and WET_VALUE calibration numbers.

## Tips & troubleshooting

- Calibrate: note the reading in dry air (DRY_VALUE) and in a glass of water (WET_VALUE).
- Do not put the electronics part in water, only the probe.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
