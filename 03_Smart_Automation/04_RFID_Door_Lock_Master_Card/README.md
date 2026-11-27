# RFID Door Lock with Master Card (add/remove cards without coding)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

A real access-control system. Allowed cards open the door (servo lock) for 3 seconds. A MASTER card lets you add or remove cards on the spot - no re-uploading code. Cards are saved in EEPROM, so they stay after power-off.

## Components

- Arduino UNO
- RC522 RFID reader + cards / tags
- SG90 servo (lock bolt) or relay + 12 V solenoid lock
- Green LED, red LED, 2x 220 ohm, buzzer

## Wiring

| From | To | Note |
|---|---|---|
| RC522 SDA | D10 |  |
| RC522 SCK | D13 |  |
| RC522 MOSI | D11 |  |
| RC522 MISO | D12 |  |
| RC522 RST | D9 |  |
| RC522 3.3V | 3.3V |  |
| Servo | D3 |  |
| Buzzer + | D4 |  |
| Green LED | D5 |  |
| Red LED | D6 |  |

## Libraries

- MFRC522 by GithubCommunity
- Servo, EEPROM (built in)

## How it works

1. Upload module guide 07 to read your master card UID, then put it in MASTER_UID.
2. Normal: allowed card -> green + unlock; unknown card -> red + long beep.
3. Scan MASTER -> both LEDs blink (program mode). Scan any card: not saved -> it is ADDED; already saved -> it is REMOVED. Scan MASTER again to exit.
4. Up to 20 cards are stored in EEPROM.

## Tips & troubleshooting

- Keep the master card safe - it is the admin key!

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
