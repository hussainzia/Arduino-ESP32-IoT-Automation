/*
  ============================================================
  PROJECT : RFID Door Lock with Master Card (add/remove cards without coding)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    A real access-control system. Allowed cards open the door
    (servo lock) for 3 seconds. A MASTER card lets you add or
    remove cards on the spot - no re-uploading code. Cards are
    saved in EEPROM, so they stay after power-off.

  PARTS
    - Arduino UNO
    - RC522 RFID reader + cards / tags
    - SG90 servo (lock bolt) or relay + 12 V solenoid lock
    - Green LED, red LED, 2x 220 ohm, buzzer

  WIRING
    RC522 SDA  -> D10
    RC522 SCK  -> D13
    RC522 MOSI -> D11
    RC522 MISO -> D12
    RC522 RST  -> D9
    RC522 3.3V -> 3.3V
    Servo      -> D3
    Buzzer +   -> D4
    Green LED  -> D5
    Red LED    -> D6

  LIBRARIES
    - MFRC522 by GithubCommunity
    - Servo, EEPROM (built in)

  HOW IT WORKS
    1. Upload module guide 07 to read your master card UID, then put it in MASTER_UID.
    2. Normal: allowed card -> green + unlock; unknown card -> red + long beep.
    3. Scan MASTER -> both LEDs blink (program mode). Scan any card:
       not saved -> it is ADDED; already saved -> it is REMOVED.
       Scan MASTER again to exit.
    4. Up to 20 cards are stored in EEPROM.

  TIPS
    - Keep the master card safe - it is the admin key!
  ============================================================
*/

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <EEPROM.h>

#define SS_PIN 10
#define RST_PIN 9
#define SERVO_PIN 3
#define BUZZER 4
#define GREEN_LED 5
#define RED_LED 6

#define LOCKED_ANGLE   0
#define UNLOCKED_ANGLE 90
#define MAX_CARDS 20

byte MASTER_UID[4] = {0xDE, 0xAD, 0xBE, 0xEF};   // <-- put YOUR master card here

MFRC522 rfid(SS_PIN, RST_PIN);
Servo lock;
bool programMode = false;
byte uid[4];

// EEPROM: address 0 = card count, then 4 bytes per card

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  lock.attach(SERVO_PIN);
  lock.write(LOCKED_ANGLE);
  if (EEPROM.read(0) > MAX_CARDS) EEPROM.write(0, 0);   // fresh EEPROM
  Serial.print("Saved cards: ");
  Serial.println(EEPROM.read(0));
}

void loop() {
  if (programMode) {                     // blink both LEDs
    bool b = (millis() / 300) % 2;
    digitalWrite(GREEN_LED, b);
    digitalWrite(RED_LED, !b);
  }

  if (!readCard()) return;
  printUid();

  if (sameUid(uid, MASTER_UID)) {
    programMode = !programMode;
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);
    Serial.println(programMode ? "PROGRAM MODE" : "NORMAL MODE");
    beep(programMode ? 2 : 1, 100);
    return;
  }

  int index = findCard(uid);
  if (programMode) {
    if (index >= 0) { removeCard(index); Serial.println("Card REMOVED"); beep(3, 80); }
    else if (addCard(uid))              { Serial.println("Card ADDED");   beep(1, 400); }
    else                                { Serial.println("Memory full");  beep(5, 50); }
    return;
  }

  if (index >= 0) grantAccess();
  else            denyAccess();
}

bool readCard() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return false;
  for (int i = 0; i < 4; i++) uid[i] = rfid.uid.uidByte[i];
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  return true;
}

void grantAccess() {
  Serial.println("ACCESS GRANTED");
  digitalWrite(GREEN_LED, HIGH);
  tone(BUZZER, 2000, 150);
  lock.write(UNLOCKED_ANGLE);
  delay(3000);
  lock.write(LOCKED_ANGLE);
  digitalWrite(GREEN_LED, LOW);
}

void denyAccess() {
  Serial.println("ACCESS DENIED");
  digitalWrite(RED_LED, HIGH);
  tone(BUZZER, 400, 1000);
  delay(1200);
  digitalWrite(RED_LED, LOW);
}

bool sameUid(byte a[4], byte b[4]) {
  for (int i = 0; i < 4; i++) if (a[i] != b[i]) return false;
  return true;
}

int findCard(byte card[4]) {
  int count = EEPROM.read(0);
  for (int c = 0; c < count; c++) {
    byte stored[4];
    for (int i = 0; i < 4; i++) stored[i] = EEPROM.read(1 + c * 4 + i);
    if (sameUid(stored, card)) return c;
  }
  return -1;
}

bool addCard(byte card[4]) {
  int count = EEPROM.read(0);
  if (count >= MAX_CARDS) return false;
  for (int i = 0; i < 4; i++) EEPROM.write(1 + count * 4 + i, card[i]);
  EEPROM.write(0, count + 1);
  return true;
}

void removeCard(int index) {
  int count = EEPROM.read(0);
  // move the last card into the removed slot
  for (int i = 0; i < 4; i++) EEPROM.write(1 + index * 4 + i, EEPROM.read(1 + (count - 1) * 4 + i));
  EEPROM.write(0, count - 1);
}

void beep(int times, int ms) {
  for (int i = 0; i < times; i++) { tone(BUZZER, 1500, ms); delay(ms + 80); }
}

void printUid() {
  Serial.print("Card: ");
  for (int i = 0; i < 4; i++) {
    Serial.print("0x");
    if (uid[i] < 0x10) Serial.print("0");
    Serial.print(uid[i], HEX);
    Serial.print(i < 3 ? ", " : "\n");
  }
}
