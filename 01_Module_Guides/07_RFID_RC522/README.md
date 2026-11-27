# RFID Reader (RC522) - read card UID

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Reads the unique ID (UID) of RFID cards and key tags. Copy the printed UID into door-lock / attendance projects.

## Components

- Arduino UNO
- RC522 RFID module + card / key tag

## Wiring

| From | To | Note |
|---|---|---|
| RC522 SDA (SS) | D10 |  |
| RC522 SCK | D13 |  |
| RC522 MOSI | D11 |  |
| RC522 MISO | D12 |  |
| RC522 RST | D9 |  |
| RC522 3.3V | 3.3V | NOT 5V |
| RC522 GND | GND |  |
| RC522 IRQ | not connected |  |

## Libraries

- MFRC522 by GithubCommunity (miguelbalboa)

## How it works

1. Hold a card near the reader.
2. The UID is printed like "A3 4F 1B 9C".

## Tips & troubleshooting

- Nothing happens? Re-check the 3.3V pin and SPI wires; the RC522 is NOT 5V tolerant on power.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
