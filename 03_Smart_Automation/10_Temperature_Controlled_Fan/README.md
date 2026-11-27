# Temperature Controlled Fan (speed follows temperature)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

The warmer it gets, the faster the fan spins - smoothly, not just ON/OFF. The LCD shows temperature, humidity and fan speed %. Used in server rooms, incubators and PC coolers.

## Components

- Arduino UNO
- DHT11 or DHT22
- 5 V or 12 V DC fan
- L298N (or IRLZ44N logic-level MOSFET + 1N4007 diode)
- 16x2 I2C LCD

## Wiring

| From | To | Note |
|---|---|---|
| DHT DATA | D2 |  |
| L298N ENA | D5 | PWM speed |
| L298N IN1 | D7 |  |
| L298N IN2 | D8 |  |
| Fan | L298N OUT1 / OUT2 |  |
| LCD SDA/SCL | A4 / A5 |  |

## Libraries

- DHT sensor library by Adafruit
- LiquidCrystal I2C by Frank de Brabander

## How it works

Below MIN_TEMP: fan OFF.  Above MAX_TEMP: 100 %. In between, speed rises in a straight line (linear mapping). MIN_PWM makes sure the fan actually starts spinning.

## Tips & troubleshooting

- Test by holding the DHT sensor between your fingers or using a hair dryer (low heat).

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
