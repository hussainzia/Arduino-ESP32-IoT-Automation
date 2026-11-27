/*
  ============================================================
  PROJECT : RFID Attendance System (time-stamped, IN/OUT, late marking)
  LEVEL   : Advanced
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Students tap their RFID card. The system greets them by name,
    records the date and time, marks IN or OUT automatically and
    flags late arrivals. Every record is printed as a CSV line you
    can paste straight into Excel / Google Sheets.

  PARTS
    - Arduino UNO
    - RC522 RFID reader + cards
    - DS3231 RTC module
    - 16x2 I2C LCD
    - Buzzer, green LED

  WIRING
    RC522 SDA  -> D10
    RC522 SCK  -> D13
    RC522 MOSI -> D11
    RC522 MISO -> D12
    RC522 RST  -> D9
    RC522 3.3V -> 3.3V
    RTC SDA / SCL -> A4 / A5   (shared with the LCD)
    LCD SDA / SCL -> A4 / A5
    Buzzer +   -> D8
    Green LED  -> D7

  LIBRARIES
    - MFRC522 by GithubCommunity
    - RTClib by Adafruit
    - LiquidCrystal I2C by Frank de Brabander

  HOW IT WORKS
    1. Add your students' card UIDs and names to the table (read UIDs with module guide 07).
    2. First tap of the day = IN, next tap = OUT, and so on.
    3. Taps within 60 s of the last one are ignored (double-tap protection).
    4. Open Serial Monitor (9600), copy the CSV lines into Excel.

  TIPS
    - For an online version, send the same data to Google Sheets with an ESP32.
    - Add an SD card module to save the CSV automatically (advanced).
  ============================================================
*/

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 10
#define RST_PIN 9
#define BUZZER 8
#define GREEN_LED 7
#define LATE_HOUR 8
#define LATE_MINUTE 15

struct Student {
  byte uid[4];
  const char* name;
  bool isIn;
  unsigned long lastTap;
};

Student students[] = {
  {{0xA3, 0x4F, 0x1B, 0x9C}, "Ali",    false, 0},
  {{0x12, 0x34, 0x56, 0x78}, "Fatima", false, 0},
  {{0x9A, 0xBC, 0xDE, 0xF0}, "Usman",  false, 0},
};
const int NUM_STUDENTS = sizeof(students) / sizeof(students[0]);

MFRC522 rfid(SS_PIN, RST_PIN);
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  lcd.init();
  lcd.backlight();

  if (!rtc.begin()) { lcd.print("RTC missing!"); while (true); }
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  Serial.println("Date,Time,Name,Status,Remark");   // CSV header
}

void loop() {
  showClock();
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  int s = findStudent(rfid.uid.uidByte);
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  DateTime now = rtc.now();

  lcd.clear();
  if (s < 0) {
    lcd.print("Unknown card!");
    tone(BUZZER, 400, 800);
    delay(1500);
    return;
  }
  if (millis() - students[s].lastTap < 60000UL && students[s].lastTap != 0) {
    lcd.print("Already marked");
    delay(1200);
    return;
  }

  students[s].lastTap = millis();
  students[s].isIn = !students[s].isIn;
  bool late = students[s].isIn &&
              (now.hour() > LATE_HOUR || (now.hour() == LATE_HOUR && now.minute() > LATE_MINUTE));

  // ---- LCD ----
  lcd.print(students[s].isIn ? "Welcome " : "Bye ");
  lcd.print(students[s].name);
  lcd.setCursor(0, 1);
  lcd.print(students[s].isIn ? "IN  " : "OUT ");
  print2LCD(now.hour()); lcd.print(":"); print2LCD(now.minute());
  if (late) lcd.print(" LATE");

  // ---- CSV line ----
  Serial.print(now.year()); Serial.print("-"); print2(now.month()); Serial.print("-"); print2(now.day());
  Serial.print(",");
  print2(now.hour()); Serial.print(":"); print2(now.minute()); Serial.print(":"); print2(now.second());
  Serial.print(","); Serial.print(students[s].name);
  Serial.print(","); Serial.print(students[s].isIn ? "IN" : "OUT");
  Serial.print(","); Serial.println(late ? "Late" : "");

  digitalWrite(GREEN_LED, HIGH);
  tone(BUZZER, 2000, 150);
  delay(2000);
  digitalWrite(GREEN_LED, LOW);
  lcd.clear();
}

int findStudent(byte* uid) {
  for (int i = 0; i < NUM_STUDENTS; i++) {
    bool match = true;
    for (int b = 0; b < 4; b++) if (students[i].uid[b] != uid[b]) match = false;
    if (match) return i;
  }
  return -1;
}

unsigned long lastClock = 0;
void showClock() {
  if (millis() - lastClock < 1000) return;
  lastClock = millis();
  DateTime now = rtc.now();
  lcd.setCursor(0, 0);
  lcd.print("Tap your card   ");
  lcd.setCursor(0, 1);
  print2LCD(now.day()); lcd.print("/"); print2LCD(now.month()); lcd.print("  ");
  print2LCD(now.hour()); lcd.print(":"); print2LCD(now.minute()); lcd.print(":"); print2LCD(now.second());
}

void print2(int n)    { if (n < 10) Serial.print("0"); Serial.print(n); }
void print2LCD(int n) { if (n < 10) lcd.print("0");    lcd.print(n); }
