# Buzzer - beeps, siren and a melody

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Plays a beep, a police-style siren and the folk tune "Twinkle Twinkle Little Star" on a passive buzzer.

## Components

- Arduino UNO
- Passive buzzer (active buzzers only make one tone)

## Wiring

| From | To | Note |
|---|---|---|
| Buzzer + | D8 |  |
| Buzzer - | GND |  |

## How it works

tone(pin, frequency, duration) makes a square wave. Each note is a frequency in Hz (C4 = 262 Hz, A4 = 440 Hz).

## Tips & troubleshooting

- Active buzzer: just use digitalWrite HIGH/LOW instead of tone().
- tone() uses Timer2, which disables PWM on pins 3 and 11 on the UNO.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
