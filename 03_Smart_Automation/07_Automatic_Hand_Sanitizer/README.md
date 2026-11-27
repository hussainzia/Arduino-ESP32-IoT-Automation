# Automatic Touch-free Hand Sanitizer Dispenser

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Put your hand under the nozzle and a small pump sprays one dose. It counts uses and blinks a "refill soon" LED after REFILL_AFTER doses. Holding your hand there won't empty the bottle - you must remove it before the next dose.

## Components

- Arduino UNO
- IR obstacle sensor (FC-51) facing down
- 5V relay + small DC pump (or a servo pressing a pump bottle)
- LED + 220 ohm, push button (reset counter)

## Wiring

| From | To | Note |
|---|---|---|
| IR OUT | D2 |  |
| Relay IN | D7 |  |
| Refill LED | D13 |  |
| Reset button | D4 | other leg to GND |

## How it works

1. Hand detected -> pump ON for DOSE_TIME ms -> OFF.
2. Waits until the hand is removed before the next dose.
3. Press the button after refilling to reset the counter.

## Tips & troubleshooting

- Adjust DOSE_TIME for your pump (200-600 ms is typical).

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
