/*
  ============================================================
  PROJECT : Keypad Password Door Lock (changeable password + lockout)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Enter the PIN on a keypad to open the door. The password can
    be changed from the keypad and is saved in EEPROM. After 3
    wrong tries the keypad is locked for 30 seconds (anti-guessing).

  PARTS
    - Arduino UNO
    - 4x4 keypad
    - 16x2 I2C LCD
    - SG90 servo (lock)
    - Buzzer, green LED, red LED, 2x 220 ohm

  WIRING
    Keypad rows  -> D9, D8, D7, D6
    Keypad cols  -> D5, D4, D3, D2
    Servo        -> D10
    Buzzer +     -> D11
    Green LED    -> A1
    Red LED      -> A2
    LCD SDA/SCL  -> A4 / A5

  LIBRARIES
    - Keypad by Mark Stanley
    - LiquidCrystal I2C by Frank de Brabander
    - Servo, EEPROM (built in)

  HOW IT WORKS
    - Type PIN, press # to enter, * to clear.
    - Press A to change the password: enter old PIN #, new PIN #.
    - Default password: 1234 (saved on first run).
    - Door locks again after 5 seconds.

  TIPS
    - PIN length 4-8 digits.
    - To reset the password, change MAGIC to another number and upload again.
  ============================================================
*/

#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <EEPROM.h>

#define SERVO_PIN 10
#define BUZZER 11
#define GREEN_LED A1
#define RED_LED A2
#define LOCKED 0
#define UNLOCKED 90
#define MAGIC 0x42            // marks EEPROM as initialised
#define MAX_TRIES 3

const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo lock;
// DEMO CODE ONLY: change this before fitting the lock to a real door, because this code is public on GitHub.
// Use 6+ digits. Do not commit your real code.
String password = "1234";
String input = "";
int wrongTries = 0;

// EEPROM: [0]=MAGIC, [1]=length, [2..9]=digits

void setup() {
  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  lock.attach(SERVO_PIN);
  lock.write(LOCKED);
  lcd.init();
  lcd.backlight();
  loadPassword();
  showPrompt("Enter PIN:");
}

void loop() {
  char key = keypad.getKey();
  if (!key) return;
  tone(BUZZER, 2500, 40);

  if (key == '*') { input = ""; showPrompt("Enter PIN:"); }
  else if (key == '#') { checkPassword(); }
  else if (key == 'A') { changePassword(); }
  else if (isDigit(key) && input.length() < 8) {
    input += key;
    lcd.setCursor(input.length() - 1, 1);
    lcd.print('*');
  }
}

void checkPassword() {
  if (input == password) {
    wrongTries = 0;
    lcd.clear(); lcd.print("Access Granted");
    digitalWrite(GREEN_LED, HIGH);
    lock.write(UNLOCKED);
    tone(BUZZER, 2000, 300);
    delay(5000);
    lock.write(LOCKED);
    digitalWrite(GREEN_LED, LOW);
  } else {
    wrongTries++;
    lcd.clear(); lcd.print("Wrong PIN!");
    lcd.setCursor(0, 1); lcd.print("Tries left: "); lcd.print(MAX_TRIES - wrongTries);
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 300, 800);
    delay(1500);
    digitalWrite(RED_LED, LOW);
    if (wrongTries >= MAX_TRIES) lockout();
  }
  input = "";
  showPrompt("Enter PIN:");
}

void lockout() {
  for (int s = 30; s > 0; s--) {
    lcd.clear(); lcd.print("LOCKED OUT");
    lcd.setCursor(0, 1); lcd.print("Wait "); lcd.print(s); lcd.print(" s");
    digitalWrite(RED_LED, s % 2);
    tone(BUZZER, 1000, 100);
    delay(1000);
  }
  digitalWrite(RED_LED, LOW);
  wrongTries = 0;
}

String readCode(const char* prompt) {
  showPrompt(prompt);
  String code = "";
  while (true) {
    char k = keypad.getKey();
    if (!k) continue;
    tone(BUZZER, 2500, 40);
    if (k == '#') return code;
    if (k == '*') return "";
    if (isDigit(k) && code.length() < 8) {
      code += k;
      lcd.setCursor(code.length() - 1, 1);
      lcd.print('*');
    }
  }
}

void changePassword() {
  if (readCode("Old PIN:") != password) {
    lcd.clear(); lcd.print("Wrong old PIN");
    tone(BUZZER, 300, 600); delay(1500);
  } else {
    String newPin = readCode("New PIN (4-8):");
    if (newPin.length() >= 4) {
      password = newPin;
      savePassword();
      lcd.clear(); lcd.print("PIN changed!");
      tone(BUZZER, 2000, 400);
    } else {
      lcd.clear(); lcd.print("Too short");
    }
    delay(1500);
  }
  input = "";
  showPrompt("Enter PIN:");
}

void showPrompt(const char* text) {
  lcd.clear();
  lcd.print(text);
  lcd.setCursor(0, 1);
}

void savePassword() {
  EEPROM.update(0, MAGIC);
  EEPROM.update(1, password.length());
  for (unsigned int i = 0; i < password.length(); i++) EEPROM.update(2 + i, password[i]);
}

void loadPassword() {
  if (EEPROM.read(0) != MAGIC) { savePassword(); return; }   // first run: store 1234
  int len = EEPROM.read(1);
  password = "";
  for (int i = 0; i < len && i < 8; i++) password += (char)EEPROM.read(2 + i);
}
