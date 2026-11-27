# Home Security Alarm with Exit & Entry Delay

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Works like a real burglar alarm panel:

- Press ARM: you get 10 s (fast beeps) to leave the room.
- Motion while armed: 10 s entry delay to disarm (slow beeps).
- Not disarmed in time: full siren for 60 s.
A door magnetic switch (reed) can be added as a second sensor.

## Components

- Arduino UNO
- PIR sensor HC-SR501
- Magnetic door switch (reed switch, optional)
- Buzzer (or 12 V siren through a relay)
- Push button (arm/disarm), red LED + green LED

## Wiring

| From | To | Note |
|---|---|---|
| PIR OUT | D2 |  |
| Door reed | D3 | other wire to GND; closed door = LOW |
| Arm button | D4 | other leg to GND |
| Buzzer + | D8 |  |
| Red LED | D12 | armed |
| Green LED | D11 | disarmed |

## How it works

State machine: DISARMED -> EXIT_DELAY -> ARMED -> ENTRY_DELAY -> SIREN The same button arms and disarms.

## Tips & troubleshooting

- In a real system, disarming uses a keypad/RFID - combine with project 04 (RFID) or 05 (keypad)!
- No door switch? Set USE_DOOR_SENSOR to false.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
