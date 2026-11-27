/*
  ============================================================
  PROJECT : MQTT Smart Light + Light Sensor (industry-standard IoT)
  LEVEL   : Intermediate
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    MQTT is the messaging system used by real IoT products and
    Home Assistant. The ESP32 subscribes to a "set" topic to turn
    a light on/off/dim, and publishes its state and the room light
    level. Control it from any MQTT app, from anywhere.

  PARTS
    - ESP32 dev board
    - LED (or LED strip through a MOSFET) + 220 ohm resistor
    - LDR + 10k resistor

  WIRING
    LED +  -> GPIO2   (through 220 ohm)
    LED -  -> GND
    LDR    -> 3.3V and GPIO34   (10k from GPIO34 to GND)

  LIBRARIES
    - PubSubClient by Nick O'Leary
    - WiFi (ESP32 board package)

  SETUP
    1. Change DEVICE_ID to something unique (e.g. your name + roll number),
       because the public test broker is shared by everyone.
    2. Phone app: "IoT MQTT Panel" or "MQTT Dash". Broker: broker.hivemq.com, port 1883.
    3. Add a switch that publishes ON / OFF to  school/<DEVICE_ID>/light/set
       and a slider (0-100) that publishes to the same topic.
    4. Add text widgets subscribed to  .../light/state  and  .../ldr

  HOW IT WORKS
    - Messages "ON", "OFF" or a number 0-100 (brightness %) control the LED.
    - Every 5 s the light level (%) is published.

  TIPS
    - A public broker is fine for learning; use a private broker (or HiveMQ Cloud free tier with
      username/password) for anything real.
  ============================================================
*/

#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char* BROKER    = "broker.hivemq.com";
const String DEVICE_ID = "student123";        // CHANGE THIS

#define LED_PIN 2
#define LDR_PIN 34

String topicSet   = "school/" + DEVICE_ID + "/light/set";
String topicState = "school/" + DEVICE_ID + "/light/state";
String topicLdr   = "school/" + DEVICE_ID + "/ldr";

WiFiClient espClient;
PubSubClient mqtt(espClient);
int brightness = 0;
unsigned long lastPublish = 0;

void setBrightness(int percent) {
  brightness = constrain(percent, 0, 100);
  analogWrite(LED_PIN, map(brightness, 0, 100, 0, 255));
  mqtt.publish(topicState.c_str(), String(brightness).c_str(), true);   // retained
}

void onMessage(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  msg.trim();
  msg.toUpperCase();
  Serial.print("Received: "); Serial.println(msg);

  if (msg == "ON")       setBrightness(100);
  else if (msg == "OFF") setBrightness(0);
  else                   setBrightness(msg.toInt());
}

void connectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting MQTT...");
    String clientId = "esp32-" + DEVICE_ID + "-" + String(random(0xffff), HEX);
    if (mqtt.connect(clientId.c_str())) {
      Serial.println("connected");
      mqtt.subscribe(topicSet.c_str());
    } else {
      Serial.print("failed, rc=");
      Serial.println(mqtt.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi connected");

  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(onMessage);
  Serial.println("Control topic: " + topicSet);
}

void loop() {
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  if (millis() - lastPublish > 5000) {
    lastPublish = millis();
    int light = map(analogRead(LDR_PIN), 0, 4095, 0, 100);
    mqtt.publish(topicLdr.c_str(), String(light).c_str());
  }
}
