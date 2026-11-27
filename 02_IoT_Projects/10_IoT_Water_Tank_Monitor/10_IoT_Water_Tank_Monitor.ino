/*
  ============================================================
  PROJECT : IoT Water Tank Level Monitor + Automatic Pump
  LEVEL   : Intermediate
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    An ultrasonic sensor on the tank lid measures the water level.
    The pump starts automatically when the tank is low and stops
    when it is full - no more overflowing tanks. A web page shows
    an animated tank with the level in %.

  PARTS
    - ESP32 dev board
    - HC-SR04 (or waterproof JSN-SR04T) ultrasonic sensor
    - Relay module + pump (low-voltage DC pump for the model)
    - 1k + 2k resistors

  WIRING
    HC-SR04 TRIG -> GPIO19
    HC-SR04 ECHO -> 1k -> GPIO18 -> 2k -> GND   (5 V to 3.3 V divider)
    HC-SR04 VCC  -> VIN (5V)
    Relay IN     -> GPIO26
    Relay VCC / GND -> VIN / GND

  LIBRARIES
    - WiFi, WebServer (ESP32 board package)

  HOW IT WORKS
    1. level % = (TANK_HEIGHT - distance) / (TANK_HEIGHT - FULL_GAP) * 100
    2. Hysteresis: pump ON below PUMP_ON_LEVEL, OFF above PUMP_OFF_LEVEL.
       The gap stops the pump from switching on/off every second.
    3. Dry-run safety: if the pump runs MAX_PUMP_TIME without the level
       rising, it stops (well or source may be empty).

  SAFETY
    - Use low-voltage pumps for school models. Mains pumps need an electrician.

  TIPS
    - TANK_HEIGHT = distance from the sensor to the tank bottom (cm).
    - FULL_GAP = distance from the sensor to the water when full (sensor needs ~5 cm minimum).
  ============================================================
*/

#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define TRIG 19
#define ECHO 18
#define PUMP_PIN 26
#define PUMP_ON  LOW
#define PUMP_OFF HIGH

#define TANK_HEIGHT    100     // cm
#define FULL_GAP       10      // cm
#define PUMP_ON_LEVEL  20      // %
#define PUMP_OFF_LEVEL 95      // %
#define MAX_PUMP_TIME  600000UL  // 10 min dry-run protection

WebServer server(80);
int level = 0;
bool pumpRunning = false, dryRunFault = false, autoMode = true;
unsigned long pumpStartedAt = 0, lastRead = 0;
int levelAtStart = 0;

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Water Tank</title><style>
body{font-family:sans-serif;background:#0c4a6e;color:#fff;text-align:center;padding:14px}
#tank{width:160px;height:260px;border:4px solid #e0f2fe;border-radius:0 0 18px 18px;margin:20px auto;position:relative;overflow:hidden}
#water{position:absolute;bottom:0;width:100%;background:linear-gradient(#38bdf8,#0284c7);transition:height 1s}
#pct{position:absolute;width:100%;top:45%;font-size:34px;font-weight:bold}
button{font-size:17px;padding:10px 18px;margin:5px;border:0;border-radius:10px;background:#0ea5e9;color:#fff}
</style></head><body><h2>Water Tank</h2>
<div id="tank"><div id="water"></div><div id="pct">--%</div></div>
<p>Pump: <b id="p">--</b> | Mode: <b id="m">--</b> <span id="f" style="color:#fca5a5"></span></p>
<button onclick="fetch('/pump?on=1')">Pump ON</button><button onclick="fetch('/pump?on=0')">Pump OFF</button>
<button onclick="fetch('/auto')">AUTO</button>
<script>
function u(){fetch('/data').then(function(r){return r.json();}).then(function(d){
water.style.height=d.l+'%';pct.innerText=d.l+'%';p.innerText=d.p?'RUNNING':'OFF';m.innerText=d.a?'AUTO':'MANUAL';
f.innerText=d.f?' DRY-RUN FAULT - check source':'';}).catch(function(){});}
u();setInterval(u,2000);
</script></body></html>
)HTML";

void pump(bool on) {
  if (on && !pumpRunning) { pumpStartedAt = millis(); levelAtStart = level; }
  pumpRunning = on;
  digitalWrite(PUMP_PIN, on ? PUMP_ON : PUMP_OFF);
}

void setup() {
  Serial.begin(115200);
  digitalWrite(PUMP_PIN, PUMP_OFF);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.print("\nOpen http://");
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send_P(200, "text/html", PAGE); });
  server.on("/data", []() {
    server.send(200, "application/json",
      "{\"l\":" + String(level) + ",\"p\":" + String(pumpRunning) + ",\"a\":" + String(autoMode) +
      ",\"f\":" + String(dryRunFault) + "}");
  });
  server.on("/pump", []() {
    autoMode = false;
    dryRunFault = false;
    pump(server.arg("on") == "1");
    server.send(200, "text/plain", "OK");
  });
  server.on("/auto", []() { autoMode = true; dryRunFault = false; server.send(200, "text/plain", "OK"); });
  server.begin();
}

void loop() {
  server.handleClient();
  if (millis() - lastRead < 1000) return;
  lastRead = millis();

  long d = readDistanceCM();
  if (d < 999) {
    level = constrain((int)((TANK_HEIGHT - d) * 100L / (TANK_HEIGHT - FULL_GAP)), 0, 100);
  }

  // Safety: never overflow, even in manual mode
  if (pumpRunning && level >= PUMP_OFF_LEVEL) pump(false);

  // Dry-run protection
  if (pumpRunning && millis() - pumpStartedAt > MAX_PUMP_TIME && level <= levelAtStart + 2) {
    pump(false);
    dryRunFault = true;
  }

  if (autoMode && !dryRunFault) {
    if (!pumpRunning && level <= PUMP_ON_LEVEL) pump(true);
  }
  Serial.printf("Level %d%%  pump %s\n", level, pumpRunning ? "ON" : "OFF");
}

long readDistanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000UL);
  if (duration == 0) return 999;
  return duration / 58;
}
