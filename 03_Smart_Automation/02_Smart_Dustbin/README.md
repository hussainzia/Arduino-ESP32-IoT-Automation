# Smart Dustbin (touch-free lid + "bin full" alert)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Wave your hand and the lid opens by itself, then closes after 3 seconds. A second sensor inside the lid measures how full the bin is: green LED = OK, red LED + beep = FULL, empty me! While full, the lid stays closed.

## Components

- Arduino UNO
- 2x HC-SR04 ultrasonic sensor
- SG90 / MG90S servo (lid)
- Green LED, red LED, 2x 220 ohm, buzzer

## Wiring

| From | To | Note |
|---|---|---|
| Hand sensor TRIG | D2 | on the outside, facing up/forward |
| Hand sensor ECHO | D3 |  |
| Level sensor TRIG | D4 | under the lid, facing down into the bin |
| Level sensor ECHO | D5 |  |
| Servo signal | D9 |  |
| Green LED | D7 |  |
| Red LED | D8 |  |
| Buzzer + | D6 |  |

## Libraries

- Servo (built in)

## How it works

1. Hand closer than HAND_DISTANCE -> open lid for OPEN_TIME.
2. Fill % = (BIN_DEPTH - distance to trash) / BIN_DEPTH.
3. Above FULL_PERCENT the red LED blinks and the lid won't open.

## Tips & troubleshooting

- Set LID_CLOSED / LID_OPEN for your servo mounting.
- Measure BIN_DEPTH (from level sensor to bin bottom) in cm.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
