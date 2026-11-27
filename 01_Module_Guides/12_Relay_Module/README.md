# Relay Module - switch lamps, pumps, fans

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano / ESP32

## About

A relay is an electric switch controlled by the Arduino. It lets a 5 V pin switch a separate high-power circuit (DC pump, 12 V fan, lamp). Type "1" or "0" in Serial Monitor.

## Components

- Arduino UNO
- 1-channel 5V relay module
- Load to switch (e.g. 5-12 V DC pump with its own battery)

## Wiring

| From | To | Note |
|---|---|---|
| Relay VCC | 5V |  |
| Relay GND | GND |  |
| Relay IN | D7 |  |
| Relay COM | Battery + | load side |
| Relay NO | Load + | load - goes to battery - |

## How it works

1. Send '1' = ON, '0' = OFF from Serial Monitor (9600, any line ending).
2. Without input it toggles every 3 seconds as a demo.

## ⚠️ Safety

- Students: use low-voltage DC loads only. 220 V mains can kill; only work with mains under an experienced adult's supervision.

## Tips & troubleshooting

- Many relay boards are "active LOW" (LOW = ON). If yours works backwards, swap RELAY_ON / RELAY_OFF.
- NO = normally open (off until relay clicks). NC = normally closed.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
