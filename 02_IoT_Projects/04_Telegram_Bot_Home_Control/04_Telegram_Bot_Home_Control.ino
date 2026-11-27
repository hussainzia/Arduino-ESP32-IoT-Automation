/*
  ============================================================
  PROJECT : Telegram Bot Home Control (chat with your house)
  LEVEL   : Intermediate
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    Send messages like /light_on or /status in Telegram and the
    ESP32 obeys from anywhere in the world. Only YOUR chat ID is
    allowed, so strangers can't control your devices.

  PARTS
    - ESP32 dev board
    - 2-channel relay module (light + fan)
    - DHT11 / DHT22 (for /status)

  WIRING
    Relay IN1 (light) -> GPIO23
    Relay IN2 (fan)   -> GPIO22
    DHT DATA          -> GPIO4
    Relay VCC -> VIN, DHT VCC -> 3.3V, all GND together

  LIBRARIES
    - UniversalTelegramBot by Brian Lough
    - ArduinoJson by Benoit Blanchon (needed by the bot library)
    - DHT sensor library by Adafruit

  SETUP
    1. In Telegram, chat with @BotFather -> /newbot -> copy the BOT TOKEN.
    2. Chat with @userinfobot (or @myidbot) to get your CHAT ID (a number).
    3. Paste both below, upload, then send /start to your bot.

  HOW IT WORKS
    Every second the ESP32 asks Telegram for new messages, checks
    the sender, runs the command and replies.
    Commands: /start /light_on /light_off /fan_on /fan_off /status

  TIPS
    - Use the "BotFather -> /setcommands" menu to add command buttons in the chat.
  ============================================================
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <DHT.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
#define BOT_TOKEN "1234567890:ABCdefYourBotToken"
#define CHAT_ID   "123456789"

#define LIGHT_PIN 23
#define FAN_PIN   22
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);
DHT dht(4, DHT22);

bool lightOn = false, fanOn = false;
unsigned long lastCheck = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LIGHT_PIN, OUTPUT); digitalWrite(LIGHT_PIN, RELAY_OFF);
  pinMode(FAN_PIN, OUTPUT);   digitalWrite(FAN_PIN, RELAY_OFF);
  dht.begin();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  client.setCACert(TELEGRAM_CERTIFICATE_ROOT);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi connected");
  bot.sendMessage(CHAT_ID, "Home bot is online. Send /start", "");
}

void loop() {
  if (millis() - lastCheck > 1000) {
    lastCheck = millis();
    int count = bot.getUpdates(bot.last_message_received + 1);
    while (count) {
      for (int i = 0; i < count; i++) handleMessage(i);
      count = bot.getUpdates(bot.last_message_received + 1);
    }
  }
}

void handleMessage(int i) {
  String chatId = bot.messages[i].chat_id;
  String text   = bot.messages[i].text;

  if (chatId != CHAT_ID) {
    bot.sendMessage(chatId, "Sorry, you are not allowed.", "");
    return;
  }

  if (text == "/start") {
    bot.sendMessage(chatId,
      "Commands:\n/light_on  /light_off\n/fan_on  /fan_off\n/status", "");
  } else if (text == "/light_on")  { setDevice(LIGHT_PIN, lightOn, true);  bot.sendMessage(chatId, "Light ON", ""); }
  else if (text == "/light_off")   { setDevice(LIGHT_PIN, lightOn, false); bot.sendMessage(chatId, "Light OFF", ""); }
  else if (text == "/fan_on")      { setDevice(FAN_PIN, fanOn, true);      bot.sendMessage(chatId, "Fan ON", ""); }
  else if (text == "/fan_off")     { setDevice(FAN_PIN, fanOn, false);     bot.sendMessage(chatId, "Fan OFF", ""); }
  else if (text == "/status") {
    String msg = "Light: " + String(lightOn ? "ON" : "OFF");
    msg += "\nFan: " + String(fanOn ? "ON" : "OFF");
    float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t)) msg += "\nTemperature: " + String(t, 1) + " C\nHumidity: " + String(h, 0) + " %";
    msg += "\nWiFi signal: " + String(WiFi.RSSI()) + " dBm";
    bot.sendMessage(chatId, msg, "");
  } else {
    bot.sendMessage(chatId, "Unknown command. Send /start", "");
  }
}

void setDevice(int pin, bool &flag, bool on) {
  flag = on;
  digitalWrite(pin, on ? RELAY_ON : RELAY_OFF);
}
