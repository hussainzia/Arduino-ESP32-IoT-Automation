# GPS Module (NEO-6M) - latitude, longitude, speed

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Gets your position from satellites and prints a Google Maps link. Used in vehicle trackers and safety devices.

## Components

- Arduino UNO
- NEO-6M GPS module with antenna

## Wiring

| From | To | Note |
|---|---|---|
| GPS VCC | 5V |  |
| GPS GND | GND |  |
| GPS TX | D4 | Arduino receives |
| GPS RX | D3 |  |

## Libraries

- TinyGPSPlus by Mikal Hart
- SoftwareSerial (built in)

## How it works

The GPS sends text sentences (NMEA). TinyGPSPlus decodes them into numbers.

## Tips & troubleshooting

- First fix needs 1-5 minutes OUTSIDE or next to a window. The module LED blinks once it has a fix.
- "Satellites: 0" indoors is normal.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
