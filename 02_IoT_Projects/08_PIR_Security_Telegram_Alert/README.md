# IoT Security Alarm - Telegram alert on motion

**Level:** Intermediate &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

When the system is ARMED and someone walks in, a PIR sensor triggers: the buzzer sounds and you get a Telegram message on your phone instantly. Arm / disarm it from Telegram.

## Components

- ESP32 dev board
- HC-SR501 PIR sensor
- Buzzer (active), red LED + 220 ohm

## Wiring

| From | To | Note |
|---|---|---|
| PIR OUT | GPIO27 |  |
| PIR VCC | VIN | 5V |
| Buzzer + | GPIO25 |  |
| LED + | GPIO2 | through 220 ohm |
| All GND | GND |  |

## Libraries

- UniversalTelegramBot by Brian Lough
- ArduinoJson by Benoit Blanchon

## Setup

Create a bot with @BotFather and get your chat ID from @userinfobot (see project 04 for details). Paste them below.

## How it works

Commands: /arm  /disarm  /silence  /status

- When armed + motion: alarm ON + message (max one message every 30 s).
- /silence stops the buzzer but keeps the system armed.

## Tips & troubleshooting

- Give the PIR 1 minute to settle after power-on (system starts disarmed).

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
