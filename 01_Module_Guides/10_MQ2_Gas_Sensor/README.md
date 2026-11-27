# Gas / Smoke Sensor (MQ-2, MQ-135 and other MQ sensors)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

MQ sensors change resistance when gas is present. MQ-2: LPG, smoke, methane.  MQ-135: air quality / CO2 / NH3. MQ-7: carbon monoxide. Same code works for all of them.

## Components

- Arduino UNO
- MQ-2 module (4 pins: VCC, GND, DO, AO)
- Buzzer

## Wiring

| From | To | Note |
|---|---|---|
| MQ VCC | 5V |  |
| MQ GND | GND |  |
| MQ AO | A0 |  |
| Buzzer + | D8 | buzzer - to GND |

## How it works

1. analogRead gives 0-1023. More gas = higher number.
2. Above THRESHOLD the buzzer sounds.

## Tips & troubleshooting

- The heater needs 1-2 minutes to warm up (24 h for best accuracy the first time).
- Watch the clean-air value in Serial Monitor and set THRESHOLD about 100-150 above it.
- Values are relative, not exact ppm, unless you calibrate.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
