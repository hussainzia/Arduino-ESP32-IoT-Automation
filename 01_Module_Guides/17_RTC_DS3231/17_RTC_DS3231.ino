/*
  ============================================================
  PROJECT : Real Time Clock (DS3231)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano / ESP32
  ============================================================
  ABOUT
    Keeps the correct date and time even when the Arduino is
    off (coin battery). Used in attendance systems, timers,
    data loggers and automatic feeders.

  PARTS
    - Arduino UNO
    - DS3231 RTC module + CR2032 battery

  WIRING
    RTC VCC -> 5V
    RTC GND -> GND
    RTC SDA -> A4
    RTC SCL -> A5

  LIBRARIES
    - RTClib by Adafruit

  HOW IT WORKS
    1. If the clock lost power, it is set to the time the sketch was compiled.
    2. Then it prints date and time every second.

  TIPS
    - To force-set the time, uncomment the rtc.adjust line in setup(), upload, then comment it again and upload once more.
  ============================================================
*/

#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;
const char* days[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

void setup() {
  Serial.begin(9600);
  if (!rtc.begin()) {
    Serial.println("RTC not found!");
    while (true);
  }
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  // rtc.adjust(DateTime(2026, 1, 1, 9, 0, 0));   // manual set: Y, M, D, h, m, s
}

void loop() {
  DateTime now = rtc.now();
  Serial.print(days[now.dayOfTheWeek()]); Serial.print(" ");
  Serial.print(now.day());   Serial.print("/");
  Serial.print(now.month()); Serial.print("/");
  Serial.print(now.year());  Serial.print("  ");
  print2(now.hour());   Serial.print(":");
  print2(now.minute()); Serial.print(":");
  print2(now.second());
  Serial.print("   Temp: ");
  Serial.print(rtc.getTemperature());
  Serial.println(" C");
  delay(1000);
}

void print2(int n) {      // prints 7 as "07"
  if (n < 10) Serial.print("0");
  Serial.print(n);
}
