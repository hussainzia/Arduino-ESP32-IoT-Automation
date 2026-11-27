/*
  ============================================================
  PROJECT : 4x4 Matrix Keypad
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    16 buttons using only 8 pins. Prints every key you press.
    Used in password locks, calculators and menus.

  PARTS
    - Arduino UNO
    - 4x4 membrane keypad

  WIRING
    Keypad pin 1 (Row 1) -> D9
    Keypad pin 2 (Row 2) -> D8
    Keypad pin 3 (Row 3) -> D7
    Keypad pin 4 (Row 4) -> D6
    Keypad pin 5 (Col 1) -> D5
    Keypad pin 6 (Col 2) -> D4
    Keypad pin 7 (Col 3) -> D3
    Keypad pin 8 (Col 4) -> D2

  LIBRARIES
    - Keypad by Mark Stanley, Alexander Brevig

  HOW IT WORKS
    The library scans rows and columns; getKey() returns the
    pressed key, or 0 (NO_KEY) if none.

  TIPS
    - Wrong characters? The keypad cable is reversed; swap the rowPins and colPins order.
  ============================================================
*/

#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  Serial.println("Press a key");
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    Serial.print("Key: ");
    Serial.println(key);
  }
}
