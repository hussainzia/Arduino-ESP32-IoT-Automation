# RFID Attendance System (time-stamped, IN/OUT, late marking)

**Level:** Advanced &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Students tap their RFID card. The system greets them by name, records the date and time, marks IN or OUT automatically and flags late arrivals. Every record is printed as a CSV line you can paste straight into Excel / Google Sheets.

## Components

- Arduino UNO
- RC522 RFID reader + cards
- DS3231 RTC module
- 16x2 I2C LCD
- Buzzer, green LED

## Wiring

| From | To | Note |
|---|---|---|
| RC522 SDA | D10 |  |
| RC522 SCK | D13 |  |
| RC522 MOSI | D11 |  |
| RC522 MISO | D12 |  |
| RC522 RST | D9 |  |
| RC522 3.3V | 3.3V |  |
| RTC SDA / SCL | A4 / A5 | shared with the LCD |
| LCD SDA / SCL | A4 / A5 |  |
| Buzzer + | D8 |  |
| Green LED | D7 |  |

## Libraries

- MFRC522 by GithubCommunity
- RTClib by Adafruit
- LiquidCrystal I2C by Frank de Brabander

## How it works

1. Add your students' card UIDs and names to the table (read UIDs with module guide 07).
2. First tap of the day = IN, next tap = OUT, and so on.
3. Taps within 60 s of the last one are ignored (double-tap protection).
4. Open Serial Monitor (9600), copy the CSV lines into Excel.

## Tips & troubleshooting

- For an online version, send the same data to Google Sheets with an ESP32.
- Add an SD card module to save the CSV automatically (advanced).

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
