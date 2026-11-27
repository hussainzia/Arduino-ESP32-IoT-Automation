# Keypad Password Door Lock (changeable password + lockout)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Enter the PIN on a keypad to open the door. The password can be changed from the keypad and is saved in EEPROM. After 3 wrong tries the keypad is locked for 30 seconds (anti-guessing).

## Components

- Arduino UNO
- 4x4 keypad
- 16x2 I2C LCD
- SG90 servo (lock)
- Buzzer, green LED, red LED, 2x 220 ohm

## Wiring

| From | To | Note |
|---|---|---|
| Keypad rows | D9, D8, D7, D6 |  |
| Keypad cols | D5, D4, D3, D2 |  |
| Servo | D10 |  |
| Buzzer + | D11 |  |
| Green LED | A1 |  |
| Red LED | A2 |  |
| LCD SDA/SCL | A4 / A5 |  |

## Libraries

- Keypad by Mark Stanley
- LiquidCrystal I2C by Frank de Brabander
- Servo, EEPROM (built in)

## How it works

- Type PIN, press # to enter, * to clear.
- Press A to change the password: enter old PIN #, new PIN #.
- Default password: 1234 (saved on first run).
- Door locks again after 5 seconds.

## Tips & troubleshooting

- PIN length 4-8 digits.
- To reset the password, change MAGIC to another number and upload again.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
