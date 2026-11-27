# Smart Stick for the Visually Impaired

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino Nano (small enough to fit on a stick)

## About

An assistive stick that "sees" for the user:

- Obstacle ahead: beeps + vibrates FASTER as it gets closer
- Water / puddle on the ground: different double-beep warning
- Dark surroundings: a bright LED turns on so others can see the user
- Panic button: loud siren to call for help
A meaningful project for science fairs.

## Components

- Arduino Nano
- HC-SR04 ultrasonic sensor
- Water / rain sensor (placed at the stick's bottom)
- LDR + 10k resistor
- Coin vibration motor + 2N2222 transistor + 1k resistor + 1N4148 diode
- Buzzer, push button, bright white LED + 100 ohm
- 9 V battery or 2x 18650 with switch

## Wiring

| From | To | Note |
|---|---|---|
| HC-SR04 TRIG | D9 |  |
| HC-SR04 ECHO | D10 |  |
| Water sensor AO | A0 |  |
| LDR divider | A1 | 5V - LDR - A1 - 10k - GND |
| Vibration motor (via transistor base, 1k) | D6 |  |
| Buzzer + | D8 |  |
| Panic button | D2 | other leg to GND |
| White LED | D12 | through 100 ohm |

## How it works

Pause between beeps = distance x 10 ms (closer = faster). Below 15 cm the alarm is continuous.

## Tips & troubleshooting

- Mount the ultrasonic sensor at knee height, pointing slightly downward.
- Test WATER_LEVEL by dipping the water sensor in a glass.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
