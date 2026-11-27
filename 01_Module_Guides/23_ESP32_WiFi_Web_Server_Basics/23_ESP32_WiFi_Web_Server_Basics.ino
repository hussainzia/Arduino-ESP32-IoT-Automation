/*
  ============================================================
  PROJECT : ESP32 WiFi Basics - control an LED from your phone
  LEVEL   : Beginner
  BOARD   : ESP32 Dev Module (DOIT ESP32 DEVKIT V1)
  ============================================================
  ABOUT
    Your first IoT project. The ESP32 joins your WiFi and shows
    a web page with ON / OFF buttons for an LED. Every IoT
    project in this repo builds on this idea.

  PARTS
    - ESP32 dev board
    - LED + 220 ohm resistor (or use the built-in LED on GPIO2)

  WIRING
    LED + (long leg) -> GPIO2   (through 220 ohm)
    LED -            -> GND

  LIBRARIES
    - WiFi, WebServer (included with the ESP32 board package)

  SETUP
    1. Arduino IDE -> File -> Preferences -> Additional boards manager URLs:
       https://espressif.github.io/arduino-esp32/package_esp32_index.json
    2. Tools -> Board -> Boards Manager -> install "esp32" by Espressif.
    3. Select board "ESP32 Dev Module".
    4. Put your WiFi name and password below.

  HOW IT WORKS
    1. Upload, open Serial Monitor at 115200 baud.
    2. It prints an IP address like 192.168.1.50.
    3. Open that address in a browser on the same WiFi.

  TIPS
    - ESP32 only supports 2.4 GHz WiFi, not 5 GHz.
    - Upload stuck at "Connecting...."? Hold the BOOT button until it starts.
  ============================================================
*/

#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define LED_PIN 2

WebServer server(80);
bool ledOn = false;

String page() {
  String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<style>body{font-family:sans-serif;text-align:center;margin-top:40px}";
  html += "a{display:inline-block;padding:20px 40px;margin:10px;font-size:24px;color:#fff;border-radius:12px;text-decoration:none}";
  html += ".on{background:#16a34a}.off{background:#dc2626}</style></head><body>";
  html += "<h1>ESP32 LED</h1><p>LED is <b>";
  html += ledOn ? "ON" : "OFF";
  html += "</b></p><a class='on' href='/on'>ON</a><a class='off' href='/off'>OFF</a></body></html>";
  return html;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Open http://");
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send(200, "text/html", page()); });
  server.on("/on", []() {
    ledOn = true;  digitalWrite(LED_PIN, HIGH);
    server.sendHeader("Location", "/"); server.send(303);
  });
  server.on("/off", []() {
    ledOn = false; digitalWrite(LED_PIN, LOW);
    server.sendHeader("Location", "/"); server.send(303);
  });
  server.begin();
}

void loop() {
  server.handleClient();
}
