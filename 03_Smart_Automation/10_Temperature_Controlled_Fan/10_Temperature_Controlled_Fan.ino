/*
  ============================================================
  PROJECT : Temperature Controlled Fan (speed follows temperature)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    The warmer it gets, the faster the fan spins - smoothly,
    not just ON/OFF. The LCD shows temperature, humidity and fan
    speed %. Used in server rooms, incubators and PC coolers.

  PARTS
    - Arduino UNO
    - DHT11 or DHT22
    - 5 V or 12 V DC fan
    - L298N (or IRLZ44N logic-level MOSFET + 1N4007 diode)
    - 16x2 I2C LCD

  WIRING
    DHT DATA     -> D2
    L298N ENA    -> D5   (PWM speed)
    L298N IN1    -> D7
    L298N IN2    -> D8
    Fan          -> L298N OUT1 / OUT2
    LCD SDA/SCL  -> A4 / A5

  LIBRARIES
    - DHT sensor library by Adafruit
    - LiquidCrystal I2C by Frank de Brabander

  HOW IT WORKS
    Below MIN_TEMP: fan OFF.  Above MAX_TEMP: 100 %.
    In between, speed rises in a straight line (linear mapping).
    MIN_PWM makes sure the fan actually starts spinning.

  TIPS
    - Test by holding the DHT sensor between your fingers or using a hair dryer (low heat).
  ============================================================
*/

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHT_PIN 2
#define FAN_PWM 5
#define FAN_IN1 7
#define FAN_IN2 8

#define MIN_TEMP 26.0
#define MAX_TEMP 34.0
#define MIN_PWM  90       // lowest PWM that starts the fan

DHT dht(DHT_PIN, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(FAN_PWM, OUTPUT);
  pinMode(FAN_IN1, OUTPUT);
  pinMode(FAN_IN2, OUTPUT);
  digitalWrite(FAN_IN1, HIGH);   // fan direction
  digitalWrite(FAN_IN2, LOW);
  dht.begin();
  lcd.init();
  lcd.backlight();
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    lcd.clear();
    lcd.print("Sensor error");
    delay(2000);
    return;
  }

  int percent;
  if (t <= MIN_TEMP)      percent = 0;
  else if (t >= MAX_TEMP) percent = 100;
  else                    percent = (int)((t - MIN_TEMP) * 100 / (MAX_TEMP - MIN_TEMP));

  int pwm = percent == 0 ? 0 : map(percent, 1, 100, MIN_PWM, 255);
  analogWrite(FAN_PWM, pwm);

  lcd.setCursor(0, 0);
  lcd.print("T:"); lcd.print(t, 1); lcd.print("C H:"); lcd.print(h, 0); lcd.print("%  ");
  lcd.setCursor(0, 1);
  lcd.print("Fan: "); lcd.print(percent); lcd.print("%      ");
  delay(2000);
}
