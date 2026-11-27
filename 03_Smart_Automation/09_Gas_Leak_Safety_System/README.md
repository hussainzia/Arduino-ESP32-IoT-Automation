# Gas Leak Safety System (alarm + exhaust fan + auto valve shut-off)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Not just an alarm - it ACTS like a real kitchen safety system:

- Gas detected -> siren + red LED
- Exhaust fan switches ON to clear the gas
- A servo turns the (model) gas valve knob to CLOSED
Green LED = safe. Press RESET after the area is safe.

## Components

- Arduino UNO
- MQ-2 gas sensor
- Buzzer, red LED, green LED, 2x 220 ohm
- Relay + 5-12 V DC fan (exhaust)
- SG90 servo (valve model), push button

## Wiring

| From | To | Note |
|---|---|---|
| MQ-2 AO | A0 |  |
| MQ-2 VCC/GND | 5V / GND |  |
| Buzzer + | D8 |  |
| Red LED | D7 |  |
| Green LED | D6 |  |
| Fan relay IN | D5 |  |
| Servo | D9 |  |
| Reset button | D2 | other leg to GND |

## Libraries

- Servo (built in)

## How it works

1. 60 s warm-up, then reads the clean-air level as a baseline.
2. Reading > baseline + ALARM_RISE -> ALARM state (latched).
3. Alarm stays until gas is gone AND reset is pressed.

## ⚠️ Safety

- This is a school model. Never rely on it in a real kitchen; use certified detectors.
- Test with an unlit lighter for 1 second only, in a ventilated room.

## Tips & troubleshooting

- Increase ALARM_RISE if it triggers too easily.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
