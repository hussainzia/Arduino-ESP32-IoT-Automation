# Smart Energy-Saving Street Light (LDR + PIR)

**Level:** Beginner &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Smarter than a normal automatic light:

- Daytime            -> OFF
- Night, empty road  -> DIM (30 %) to save energy
- Night + movement   -> FULL brightness for 10 seconds
This is how modern smart cities save up to 60 % street-light energy.

## Components

- Arduino UNO
- LDR + 10k resistor
- PIR sensor (HC-SR501)
- White LEDs (3-5) with 220 ohm resistors, or LED strip + MOSFET (IRLZ44N)

## Wiring

| From | To | Note |
|---|---|---|
| LDR | 5V and A0 | 10k from A0 to GND |
| PIR OUT | D2 |  |
| LED(s) + | D9 | PWM, through 220 ohm each |
| LED(s) - | GND |  |

## How it works

1. analogRead(LDR) below DARK_LEVEL = night.
2. At night the LED runs at DIM_LEVEL using PWM.
3. Motion sets full brightness and restarts a 10 s timer.
4. Brightness changes are faded smoothly.

## Tips & troubleshooting

- Watch the LDR value in Serial Monitor at dusk and set DARK_LEVEL.
- Make a model road with several poles: each pole gets its own PIR for a "light follows the car" effect.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
