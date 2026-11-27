/*
  ============================================================
  PROJECT : IoT Weather Station with Live Web Dashboard
  LEVEL   : Beginner
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    Measures temperature, humidity, "feels like" (heat index) and
    light level, and shows them on a live dashboard on any phone
    or laptop in your home WiFi. Also remembers today's min / max.
    Open it by name: http://weather.local

  PARTS
    - ESP32 dev board
    - DHT22 (or DHT11) sensor
    - LDR + 10k resistor

  WIRING
    DHT22 VCC  -> 3.3V
    DHT22 DATA -> GPIO4
    DHT22 GND  -> GND
    LDR        -> 3.3V and GPIO34   (10k from GPIO34 to GND)

  LIBRARIES
    - DHT sensor library by Adafruit
    - WiFi, WebServer, ESPmDNS (ESP32 board package)

  HOW IT WORKS
    1. The ESP32 joins your WiFi and starts a web server.
    2. The page asks /data every 3 seconds and updates the cards (JSON).
    3. mDNS lets you type weather.local instead of the IP address.

  TIPS
    - weather.local does not work on some Android phones: use the IP from Serial Monitor.
    - Keep the DHT22 away from the ESP32 - the chip warms up a little.
  ============================================================
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DHT.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define DHT_PIN 4
#define LDR_PIN 34
DHT dht(DHT_PIN, DHT22);
WebServer server(80);

float temperature = NAN, humidity = NAN, heatIndex = NAN;
float minTemp = 1000, maxTemp = -1000;
int lightPercent = 0;
unsigned long lastRead = 0;

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Weather Station</title><style>
body{font-family:sans-serif;background:linear-gradient(#0ea5e9,#1e3a8a);color:#fff;margin:0;padding:16px;min-height:100vh}
h1{text-align:center}.g{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:12px;max-width:640px;margin:auto}
.c{background:rgba(255,255,255,.15);border-radius:16px;padding:16px;text-align:center}
.v{font-size:36px;font-weight:bold}.l{opacity:.8}
</style></head><body><h1>Weather Station</h1><div class="g">
<div class="c"><div class="l">Temperature</div><div class="v" id="t">--</div>&deg;C</div>
<div class="c"><div class="l">Humidity</div><div class="v" id="h">--</div>%</div>
<div class="c"><div class="l">Feels like</div><div class="v" id="f">--</div>&deg;C</div>
<div class="c"><div class="l">Light</div><div class="v" id="li">--</div>%</div>
<div class="c"><div class="l">Today min / max</div><div class="v" style="font-size:24px"><span id="mn">--</span> / <span id="mx">--</span></div>&deg;C</div>
</div><script>
function u(){fetch('/data').then(function(r){return r.json();}).then(function(d){
for(var k in d){var e=document.getElementById(k);if(e)e.innerText=d[k];}}).catch(function(){});}
u();setInterval(u,3000);
</script></body></html>
)HTML";

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.print("\nOpen http://");
  Serial.println(WiFi.localIP());
  if (MDNS.begin("weather")) Serial.println("or http://weather.local");

  server.on("/", []() { server.send_P(200, "text/html", PAGE); });
  server.on("/data", []() {
    String json = "{";
    json += "\"t\":\""  + String(temperature, 1) + "\",";
    json += "\"h\":\""  + String(humidity, 0) + "\",";
    json += "\"f\":\""  + String(heatIndex, 1) + "\",";
    json += "\"li\":\"" + String(lightPercent) + "\",";
    json += "\"mn\":\"" + String(minTemp, 1) + "\",";
    json += "\"mx\":\"" + String(maxTemp, 1) + "\"}";
    server.send(200, "application/json", json);
  });
  server.begin();
}

void loop() {
  server.handleClient();

  if (millis() - lastRead > 3000) {
    lastRead = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      temperature = t;
      humidity = h;
      heatIndex = dht.computeHeatIndex(t, h, false);
      if (t < minTemp) minTemp = t;
      if (t > maxTemp) maxTemp = t;
    }
    lightPercent = map(analogRead(LDR_PIN), 0, 4095, 0, 100);
  }
}
