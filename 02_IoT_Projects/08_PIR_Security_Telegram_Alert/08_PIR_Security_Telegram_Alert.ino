/*
  ============================================================
  PROJECT : IoT Security Alarm - Telegram alert on motion
  LEVEL   : Intermediate
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    When the system is ARMED and someone walks in, a PIR sensor
    triggers: the buzzer sounds and you get a Telegram message
    on your phone instantly. Arm / disarm it from Telegram.

  PARTS
    - ESP32 dev board
    - HC-SR501 PIR sensor
    - Buzzer (active), red LED + 220 ohm

  WIRING
    PIR OUT  -> GPIO27
    PIR VCC  -> VIN (5V)
    Buzzer + -> GPIO25
    LED +    -> GPIO2   (through 220 ohm)
    All GND  -> GND

  LIBRARIES
    - UniversalTelegramBot by Brian Lough
    - ArduinoJson by Benoit Blanchon

  SETUP
    Create a bot with @BotFather and get your chat ID from @userinfobot
    (see project 04 for details). Paste them below.

  HOW IT WORKS
    Commands: /arm  /disarm  /silence  /status
    - When armed + motion: alarm ON + message (max one message every 30 s).
    - /silence stops the buzzer but keeps the system armed.

  TIPS
    - Give the PIR 1 minute to settle after power-on (system starts disarmed).
  ============================================================
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
#define BOT_TOKEN "1234567890:ABCdefYourBotToken"
#define CHAT_ID   "123456789"

#define PIR_PIN    27
#define BUZZER_PIN 25
#define LED_PIN    2
#define ALERT_COOLDOWN 30000UL

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

bool armed = false;
bool alarmOn = false;
unsigned long lastAlert = 0, lastCheck = 0;
int alertCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  client.setCACert(TELEGRAM_CERTIFICATE_ROOT);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  bot.sendMessage(CHAT_ID, "Security system online (DISARMED).\nSend /arm to activate.", "");
}

void loop() {
  // ----- motion check -----
  if (armed && digitalRead(PIR_PIN) == HIGH) {
    alarmOn = true;
    if (millis() - lastAlert > ALERT_COOLDOWN || alertCount == 0) {
      lastAlert = millis();
      alertCount++;
      bot.sendMessage(CHAT_ID, "ALERT! Motion detected! (#" + String(alertCount) + ")\n/silence or /disarm", "");
    }
  }

  // ----- alarm output (blinking) -----
  bool blink = (millis() / 250) % 2;
  digitalWrite(BUZZER_PIN, alarmOn && blink);
  digitalWrite(LED_PIN, armed && (alarmOn ? blink : true));

  // ----- Telegram commands -----
  if (millis() - lastCheck > 1500) {
    lastCheck = millis();
    int n = bot.getUpdates(bot.last_message_received + 1);
    for (int i = 0; i < n; i++) {
      if (bot.messages[i].chat_id != CHAT_ID) continue;
      String t = bot.messages[i].text;
      if (t == "/arm")          { armed = true; alertCount = 0; bot.sendMessage(CHAT_ID, "ARMED", ""); }
      else if (t == "/disarm")  { armed = false; alarmOn = false; bot.sendMessage(CHAT_ID, "DISARMED", ""); }
      else if (t == "/silence") { alarmOn = false; bot.sendMessage(CHAT_ID, "Buzzer silenced, still armed", ""); }
      else bot.sendMessage(CHAT_ID, String("Status: ") + (armed ? "ARMED" : "DISARMED") +
                                    "\nAlerts: " + alertCount + "\nCommands: /arm /disarm /silence /status", "");
    }
  }
}
