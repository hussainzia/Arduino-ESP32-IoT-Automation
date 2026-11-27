# Water Level Indicator & Automatic Pump Controller

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Shows the tank level as % and a bar graph on the LCD and controls the pump automatically: ON when low, OFF when full. Beeps when the tank becomes full. (WiFi version: 02_IoT_Projects -> 10.)

## Components

- Arduino UNO
- HC-SR04 ultrasonic sensor (on the tank lid, facing down)
- 16x2 I2C LCD
- Relay module + pump, buzzer

## Wiring

| From | To | Note |
|---|---|---|
| HC-SR04 TRIG | D9 |  |
| HC-SR04 ECHO | D10 |  |
| Relay IN | D7 |  |
| Buzzer + | D8 |  |
| LCD SDA/SCL | A4 / A5 |  |

## Libraries

- LiquidCrystal I2C by Frank de Brabander

## How it works

- Hysteresis: ON below LOW_LEVEL %, OFF above HIGH_LEVEL %.
- LCD row 2 draws a 16-block bar graph.

## Tips & troubleshooting

- Set TANK_HEIGHT and FULL_GAP for your tank (see 02_IoT_Projects -> 10 notes).

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
