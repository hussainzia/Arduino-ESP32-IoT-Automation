# Real Time Clock (DS3231)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano / ESP32

## About

Keeps the correct date and time even when the Arduino is off (coin battery). Used in attendance systems, timers, data loggers and automatic feeders.

## Components

- Arduino UNO
- DS3231 RTC module + CR2032 battery

## Wiring

| From | To | Note |
|---|---|---|
| RTC VCC | 5V |  |
| RTC GND | GND |  |
| RTC SDA | A4 |  |
| RTC SCL | A5 |  |

## Libraries

- RTClib by Adafruit

## How it works

1. If the clock lost power, it is set to the time the sketch was compiled.
2. Then it prints date and time every second.

## Tips & troubleshooting

- To force-set the time, uncomment the rtc.adjust line in setup(), upload, then comment it again and upload once more.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
