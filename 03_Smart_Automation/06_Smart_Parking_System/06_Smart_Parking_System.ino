/*
  ============================================================
  PROJECT : Smart Car Parking System (slot detection + auto gate)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Each parking slot has its own IR sensor, so the LCD shows
    exactly WHICH slots are free. The barrier gate opens for
    arriving cars only if a slot is free; it always opens for
    leaving cars. Shows "PARKING FULL" when needed.

  PARTS
    - Arduino UNO
    - 6x IR obstacle sensor (2 for the gate, 4 for slots)
    - SG90 servo (barrier arm)
    - 16x2 I2C LCD
    - Cardboard / foam board model with toy cars

  WIRING
    Entry IR OUT  -> D2   (outside the gate)
    Exit IR OUT   -> D3   (inside the gate)
    Slot 1 IR OUT -> D4
    Slot 2 IR OUT -> D5
    Slot 3 IR OUT -> D6
    Slot 4 IR OUT -> D7
    Servo         -> D9
    LCD SDA / SCL -> A4 / A5

  LIBRARIES
    - Servo (built in)
    - LiquidCrystal I2C by Frank de Brabander

  HOW IT WORKS
    1. Slot sensors: LOW = car present.
    2. Row 1 of the LCD: "Free: 2/4". Row 2: "S1:X S2:- ..." (X = taken).
    3. Car at entry + free slot -> gate up until the car passes.
    4. Car at exit -> gate up.

  TIPS
    - Adjust each IR sensor so it sees the toy car but not the floor.
  ============================================================
*/

#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define ENTRY_IR 2
#define EXIT_IR  3
#define SERVO_PIN 9
#define GATE_DOWN 0
#define GATE_UP   90
#define DETECTED LOW

const int slotPins[4] = {4, 5, 6, 7};
Servo gate;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(ENTRY_IR, INPUT);
  pinMode(EXIT_IR, INPUT);
  for (int i = 0; i < 4; i++) pinMode(slotPins[i], INPUT);
  gate.attach(SERVO_PIN);
  gate.write(GATE_DOWN);
  lcd.init();
  lcd.backlight();
  lcd.print("Smart Parking");
  delay(1500);
}

void loop() {
  int freeSlots = 0;
  lcd.setCursor(0, 1);
  for (int i = 0; i < 4; i++) {
    bool taken = digitalRead(slotPins[i]) == DETECTED;
    if (!taken) freeSlots++;
    lcd.print("S"); lcd.print(i + 1);
    lcd.print(taken ? "X " : "- ");
  }

  lcd.setCursor(0, 0);
  if (freeSlots == 0) lcd.print("  PARKING FULL  ");
  else { lcd.print("Free: "); lcd.print(freeSlots); lcd.print("/4        "); }

  if (digitalRead(ENTRY_IR) == DETECTED) {
    if (freeSlots > 0) openGateUntilClear(ENTRY_IR);
    else {
      lcd.setCursor(0, 0);
      lcd.print("Sorry, FULL!    ");
      delay(1500);
    }
  } else if (digitalRead(EXIT_IR) == DETECTED) {
    openGateUntilClear(EXIT_IR);
  }
  delay(100);
}

void openGateUntilClear(int sensorPin) {
  gate.write(GATE_UP);
  lcd.setCursor(0, 0);
  lcd.print(sensorPin == ENTRY_IR ? "Welcome!        " : "Thank you!      ");
  while (digitalRead(sensorPin) == DETECTED) delay(50);   // wait for the car to move on
  delay(2000);                                            // time to pass the barrier
  gate.write(GATE_DOWN);
}
