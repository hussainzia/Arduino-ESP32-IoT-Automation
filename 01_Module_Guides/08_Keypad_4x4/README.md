# 4x4 Matrix Keypad

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

16 buttons using only 8 pins. Prints every key you press. Used in password locks, calculators and menus.

## Components

- Arduino UNO
- 4x4 membrane keypad

## Wiring

| From | To | Note |
|---|---|---|
| Keypad pin 1 (Row 1) | D9 |  |
| Keypad pin 2 (Row 2) | D8 |  |
| Keypad pin 3 (Row 3) | D7 |  |
| Keypad pin 4 (Row 4) | D6 |  |
| Keypad pin 5 (Col 1) | D5 |  |
| Keypad pin 6 (Col 2) | D4 |  |
| Keypad pin 7 (Col 3) | D3 |  |
| Keypad pin 8 (Col 4) | D2 |  |

## Libraries

- Keypad by Mark Stanley, Alexander Brevig

## How it works

The library scans rows and columns; getKey() returns the pressed key, or 0 (NO_KEY) if none.

## Tips & troubleshooting

- Wrong characters? The keypad cable is reversed; swap the rowPins and colPins order.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
