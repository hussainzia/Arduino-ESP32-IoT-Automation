/*
  ============================================================
  PROJECT : IoT Smart Plant Watering System with Dashboard
  LEVEL   : Intermediate
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    Waters your plant automatically when the soil gets dry, and
    gives you a phone dashboard: moisture gauge, pump status,
    AUTO / MANUAL mode, a "Water now" button, an adjustable dry
    threshold and a count of how many times it watered today.

  PARTS
    - ESP32 dev board
    - Capacitive soil moisture sensor v1.2
    - 5V relay module + mini DC water pump + tube + water bottle
    - Separate 5 V supply / battery for the pump

  WIRING
    Soil AO  -> GPIO34
    Soil VCC -> 3.3V
    Relay IN -> GPIO26
    Relay VCC / GND -> VIN / GND
    Relay COM -> pump supply +,  Relay NO -> pump +,  pump - -> supply -

  LIBRARIES
    - WiFi, WebServer (ESP32 board package)

  HOW IT WORKS
    1. Reads moisture every 2 s and converts it to 0-100 %.
    2. AUTO: if moisture < threshold, pump runs for PUMP_TIME, then waits
       SOAK_TIME so the water can spread before checking again
       (prevents flooding).
    3. Dashboard at the IP shown in Serial Monitor.

  TIPS
    - Calibrate SOIL_DRY (sensor in air) and SOIL_WET (sensor in water).
    - Keep the pump below the water level, and the electronics away from water.
  ============================================================
*/

#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define SOIL_PIN  34
#define PUMP_PIN  26
#define PUMP_ON   LOW
#define PUMP_OFF  HIGH
#define SOIL_DRY  3000
#define SOIL_WET  1300
#define PUMP_TIME 4000UL      // ms of watering per cycle
#define SOAK_TIME 60000UL     // ms to wait after watering

WebServer server(80);
int moisture = 0;
int threshold = 35;           // % - water below this
bool autoMode = true;
bool pumpRunning = false;
int waterCount = 0;
unsigned long pumpStopAt = 0, soakUntil = 0, lastRead = 0;

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Smart Plant</title><style>
body{font-family:sans-serif;background:#ecfdf5;text-align:center;margin:0;padding:16px;color:#064e3b}
.c{background:#fff;border-radius:16px;padding:16px;margin:12px auto;max-width:380px;box-shadow:0 2px 8px #0001}
.bar{height:26px;background:#d1fae5;border-radius:13px;overflow:hidden}#fill{height:100%;background:#10b981;width:0}
button{font-size:18px;padding:12px 20px;margin:6px;border:0;border-radius:10px;background:#059669;color:#fff}
input{width:100%}
</style></head><body><h2>&#127793; Smart Plant</h2>
<div class="c">Soil moisture: <b id="m">--</b>%<div class="bar"><div id="fill"></div></div></div>
<div class="c">Pump: <b id="p">--</b> &nbsp; Mode: <b id="a">--</b><br>Watered <b id="w">0</b> times<br>
<button onclick="fetch('/water')">Water now</button><button onclick="fetch('/mode')">Switch mode</button></div>
<div class="c">Water when below <b id="tv">35</b>%<input type="range" min="10" max="80" id="t"
 onchange="fetch('/threshold?v='+this.value)" oninput="tv.innerText=this.value"></div>
<script>
function u(){fetch('/data').then(function(r){return r.json();}).then(function(d){
m.innerText=d.m;fill.style.width=d.m+'%';p.innerText=d.p?'ON':'OFF';a.innerText=d.a?'AUTO':'MANUAL';
w.innerText=d.w;if(document.activeElement!=t){t.value=d.t;tv.innerText=d.t;}}).catch(function(){});}
u();setInterval(u,2000);
</script></body></html>
)HTML";

void startPump() {
  pumpRunning = true;
  pumpStopAt = millis() + PUMP_TIME;
  digitalWrite(PUMP_PIN, PUMP_ON);
  waterCount++;
  Serial.println("Pump ON");
}

void setup() {
  Serial.begin(115200);
  digitalWrite(PUMP_PIN, PUMP_OFF);
  pinMode(PUMP_PIN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.print("\nDashboard: http://");
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send_P(200, "text/html", PAGE); });
  server.on("/data", []() {
    String j = "{\"m\":" + String(moisture) + ",\"p\":" + String(pumpRunning) +
               ",\"a\":" + String(autoMode) + ",\"w\":" + String(waterCount) +
               ",\"t\":" + String(threshold) + "}";
    server.send(200, "application/json", j);
  });
  server.on("/water", []() { if (!pumpRunning) startPump(); server.send(200, "text/plain", "OK"); });
  server.on("/mode", []() { autoMode = !autoMode; server.send(200, "text/plain", "OK"); });
  server.on("/threshold", []() {
    threshold = constrain(server.arg("v").toInt(), 10, 80);
    server.send(200, "text/plain", "OK");
  });
  server.begin();
}

void loop() {
  server.handleClient();
  unsigned long now = millis();

  if (now - lastRead > 2000) {
    lastRead = now;
    moisture = constrain(map(analogRead(SOIL_PIN), SOIL_DRY, SOIL_WET, 0, 100), 0, 100);
  }

  if (pumpRunning && now > pumpStopAt) {
    pumpRunning = false;
    digitalWrite(PUMP_PIN, PUMP_OFF);
    soakUntil = now + SOAK_TIME;
    Serial.println("Pump OFF - soaking");
  }

  if (autoMode && !pumpRunning && now > soakUntil && moisture < threshold) {
    startPump();
  }
}
