# WiFi Smart Home - 4 appliances, phone + wall switches

**Level:** Intermediate &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

Control 4 appliances from a phone web page AND from normal push buttons. Both stay in sync. The last state is saved in flash memory, so after a power cut everything comes back the way it was - just like commercial smart switches.

## Components

- ESP32 dev board
- 4-channel 5V relay module
- 4 push buttons
- Low-voltage loads (LED strips, 12 V fan, DC pump) for testing

## Wiring

| From | To | Note |
|---|---|---|
| Relay IN1 | GPIO23 |  |
| Relay IN2 | GPIO22 |  |
| Relay IN3 | GPIO21 |  |
| Relay IN4 | GPIO19 |  |
| Relay VCC / GND | VIN (5V) / GND |  |
| Button 1 | GPIO13 | other leg to GND |
| Button 2 | GPIO14 |  |
| Button 3 | GPIO27 |  |
| Button 4 | GPIO26 |  |

## Libraries

- WiFi, WebServer, Preferences (ESP32 board package)

## How it works

1. Page shows 4 big switches; tapping one calls /toggle?n=<number>.
2. The page refreshes the state every 2 s, so button presses show up too.
3. Preferences saves each relay state in flash.

## ⚠️ Safety

- 220 V wiring is dangerous. Test with low-voltage DC loads. Only connect mains appliances with a qualified electrician and a proper enclosure.

## Tips & troubleshooting

- Relays switch the wrong way? Change RELAY_ON to HIGH.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
