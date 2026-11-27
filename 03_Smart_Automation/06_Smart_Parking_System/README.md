# Smart Car Parking System (slot detection + auto gate)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano

## About

Each parking slot has its own IR sensor, so the LCD shows exactly WHICH slots are free. The barrier gate opens for arriving cars only if a slot is free; it always opens for leaving cars. Shows "PARKING FULL" when needed.

## Components

- Arduino UNO
- 6x IR obstacle sensor (2 for the gate, 4 for slots)
- SG90 servo (barrier arm)
- 16x2 I2C LCD
- Cardboard / foam board model with toy cars

## Wiring

| From | To | Note |
|---|---|---|
| Entry IR OUT | D2 | outside the gate |
| Exit IR OUT | D3 | inside the gate |
| Slot 1 IR OUT | D4 |  |
| Slot 2 IR OUT | D5 |  |
| Slot 3 IR OUT | D6 |  |
| Slot 4 IR OUT | D7 |  |
| Servo | D9 |  |
| LCD SDA / SCL | A4 / A5 |  |

## Libraries

- Servo (built in)
- LiquidCrystal I2C by Frank de Brabander

## How it works

1. Slot sensors: LOW = car present.
2. Row 1 of the LCD: "Free: 2/4". Row 2: "S1:X S2:- ..." (X = taken).
3. Car at entry + free slot -> gate up until the car passes.
4. Car at exit -> gate up.

## Tips & troubleshooting

- Adjust each IR sensor so it sees the toy car but not the floor.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Select **Tools > Board > Arduino UNO** (or Nano) and the right port.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
