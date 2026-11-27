# Telegram Bot Home Control (chat with your house)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

Send messages like /light_on or /status in Telegram and the ESP32 obeys from anywhere in the world. Only YOUR chat ID is allowed, so strangers can't control your devices.

## Components

- ESP32 dev board
- 2-channel relay module (light + fan)
- DHT11 / DHT22 (for /status)

## Wiring

| From | To | Note |
|---|---|---|
| Relay IN1 (light) | GPIO23 |  |
| Relay IN2 (fan) | GPIO22 |  |
| DHT DATA | GPIO4 |  |
| Relay VCC | VIN, DHT VCC -> 3.3V, all GND together |  |

## Libraries

- UniversalTelegramBot by Brian Lough
- ArduinoJson by Benoit Blanchon (needed by the bot library)
- DHT sensor library by Adafruit

## Setup

1. In Telegram, chat with @BotFather -> /newbot -> copy the BOT TOKEN.
2. Chat with @userinfobot (or @myidbot) to get your CHAT ID (a number).
3. Paste both below, upload, then send /start to your bot.

## How it works

Every second the ESP32 asks Telegram for new messages, checks the sender, runs the command and replies. Commands: /start /light_on /light_off /fan_on /fan_off /status

## Tips & troubleshooting

- Use the "BotFather -> /setcommands" menu to add command buttons in the chat.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
