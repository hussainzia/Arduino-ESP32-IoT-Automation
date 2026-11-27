# Weight Sensor (Load Cell + HX711)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Turns a load cell into a digital scale (grams). Used in smart shelves, kitchen scales and inventory systems.

## Components

- Arduino UNO
- Load cell (1 kg / 5 kg / 10 kg) + HX711 amplifier
- Known weight for calibration (e.g. 100 g)

## Wiring

| From | To | Note |
|---|---|---|
| Load cell red | HX711 E+ |  |
| Load cell black | HX711 E- |  |
| Load cell white | HX711 A- |  |
| Load cell green | HX711 A+ |  |
| HX711 DT | D3 |  |
| HX711 SCK | D2 |  |
| HX711 VCC | 5V |  |
| HX711 GND | GND |  |

## Libraries

- HX711 Arduino Library by Bogdan Necula (bogde)

## How it works

1. At start-up the scale is "tared" (set to zero) - keep it empty.
2. Send 't' in Serial Monitor to tare again.
3. get_units(10) averages 10 readings for a stable value.

## Tips & troubleshooting

- Calibrate: put a known weight on, then change CALIBRATION until the reading matches. If the number is negative, make CALIBRATION negative.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
