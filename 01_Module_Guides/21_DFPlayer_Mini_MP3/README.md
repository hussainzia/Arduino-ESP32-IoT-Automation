# MP3 Player (DFPlayer Mini) - make projects talk

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Plays MP3 files from a micro SD card. Use it for voice announcements ("Access granted", "Welcome", alarms). Press the button to play the next file.

## Components

- Arduino UNO
- DFPlayer Mini + micro SD card (FAT32, max 32 GB)
- Small speaker (3 W, 4-8 ohm)
- Push button, 1k resistor

## Wiring

| From | To | Note |
|---|---|---|
| DFPlayer VCC | 5V |  |
| DFPlayer GND | GND |  |
| DFPlayer TX | D10 | Arduino RX |
| DFPlayer RX | D11 | through 1k resistor |
| DFPlayer SPK1 | Speaker + |  |
| DFPlayer SPK2 | Speaker - |  |
| Button | D2 | other leg to GND |

## Libraries

- DFRobotDFPlayerMini by DFRobot

## How it works

Files on the SD card must be named 0001.mp3, 0002.mp3 ... play(1) plays 0001.mp3.

## Tips & troubleshooting

- "Unable to begin" = check TX/RX crossing, the 1k resistor and the SD card format.
- Make free voice files with any text-to-speech website and save them as MP3.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
