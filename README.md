# Arduino & ESP32 IoT, Automation and Smart Systems

[![Compile Sketches](https://github.com/hussainzia/Arduino-ESP32-IoT-Automation/actions/workflows/compile.yml/badge.svg)](https://github.com/hussainzia/Arduino-ESP32-IoT-Automation/actions/workflows/compile.yml) ![Sketches](https://img.shields.io/badge/sketches-52-blue) ![Platform](https://img.shields.io/badge/platform-Arduino%20%7C%20ESP32-00979D) [![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE) [![PRs Welcome](https://img.shields.io/badge/PRs-welcome-brightgreen.svg)](CONTRIBUTING.md)

Ready-to-use, well-commented code for **52 projects**: module guides for every common sensor, ESP32 IoT dashboards and smart home, everyday automation, and intelligent systems for science fairs and final-year projects.

Every project is **one self-contained sketch** with the parts list and wiring written at the top of the code, plus a README with wiring tables, setup steps and troubleshooting.

> 🤖 Looking for robot cars, robotic arms and ESP32 robots? See the companion repo **[Arduino-ESP32-Robotics](https://github.com/hussainzia/Arduino-ESP32-Robotics)**.

---

## Categories

| Folder | What's inside | Projects |
|---|---|---|
| [01_Module_Guides](01_Module_Guides/) | Module Guides | 23 |
| [02_IoT_Projects](02_IoT_Projects/) | IoT Projects (ESP32) | 10 |
| [03_Smart_Automation](03_Smart_Automation/) | Smart Automation | 12 |
| [04_Intelligent_Systems](04_Intelligent_Systems/) | Intelligent Systems | 7 |

New to a sensor? Do its **Module Guide** first, then build the bigger project.

## All projects

### [Module Guides](01_Module_Guides/) (23)

| # | Project | Level | Board |
|---|---|---|---|
| 01 | [Ultrasonic Distance Sensor (HC-SR04)](01_Module_Guides/01_Ultrasonic_HC-SR04/) | Beginner | Arduino UNO / Nano |
| 02 | [IR Obstacle / Line Sensor (FC-51, TCRT5000)](01_Module_Guides/02_IR_Sensor/) | Beginner | Arduino UNO / Nano |
| 03 | [Servo Motor (SG90 / MG996R) - sweep and knob control](01_Module_Guides/03_Servo_Motor/) | Beginner | Arduino UNO / Nano |
| 04 | [Temperature & Humidity Sensor (DHT11 / DHT22)](01_Module_Guides/04_DHT11_DHT22/) | Beginner | Arduino UNO / Nano / ESP32 |
| 05 | [16x2 LCD with I2C backpack](01_Module_Guides/05_LCD_16x2_I2C/) | Beginner | Arduino UNO / Nano / ESP32 |
| 06 | [0.96" OLED Display (SSD1306, 128x64, I2C)](01_Module_Guides/06_OLED_SSD1306/) | Beginner | Arduino UNO / Nano / ESP32 |
| 07 | [RFID Reader (RC522) - read card UID](01_Module_Guides/07_RFID_RC522/) | Beginner | Arduino UNO / Nano |
| 08 | [4x4 Matrix Keypad](01_Module_Guides/08_Keypad_4x4/) | Beginner | Arduino UNO / Nano |
| 09 | [PIR Motion Sensor (HC-SR501)](01_Module_Guides/09_PIR_Motion_Sensor/) | Beginner | Arduino UNO / Nano / ESP32 |
| 10 | [Gas / Smoke Sensor (MQ-2, MQ-135 and other MQ sensors)](01_Module_Guides/10_MQ2_Gas_Sensor/) | Beginner | Arduino UNO / Nano |
| 11 | [Soil Moisture Sensor (resistive or capacitive)](01_Module_Guides/11_Soil_Moisture_Sensor/) | Beginner | Arduino UNO / Nano |
| 12 | [Relay Module - switch lamps, pumps, fans](01_Module_Guides/12_Relay_Module/) | Beginner | Arduino UNO / Nano / ESP32 |
| 13 | [Buzzer - beeps, siren and a melody](01_Module_Guides/13_Buzzer_Melody/) | Beginner | Arduino UNO / Nano |
| 14 | [Analog Joystick Module (KY-023)](01_Module_Guides/14_Joystick_Module/) | Beginner | Arduino UNO / Nano |
| 15 | [Stepper Motor 28BYJ-48 with ULN2003 driver](01_Module_Guides/15_Stepper_28BYJ48/) | Beginner | Arduino UNO / Nano |
| 16 | [MPU6050 Accelerometer + Gyroscope (tilt angles)](01_Module_Guides/16_MPU6050_Accel_Gyro/) | Intermediate | Arduino UNO / Nano / ESP32 |
| 17 | [Real Time Clock (DS3231)](01_Module_Guides/17_RTC_DS3231/) | Beginner | Arduino UNO / Nano / ESP32 |
| 18 | [GPS Module (NEO-6M) - latitude, longitude, speed](01_Module_Guides/18_GPS_NEO6M/) | Intermediate | Arduino UNO / Nano |
| 19 | [Weight Sensor (Load Cell + HX711)](01_Module_Guides/19_HX711_Load_Cell/) | Intermediate | Arduino UNO / Nano |
| 20 | [RGB LED Strip / Ring (WS2812B NeoPixel)](01_Module_Guides/20_WS2812B_NeoPixel/) | Beginner | Arduino UNO / Nano / ESP32 |
| 21 | [MP3 Player (DFPlayer Mini) - make projects talk](01_Module_Guides/21_DFPlayer_Mini_MP3/) | Intermediate | Arduino UNO / Nano |
| 22 | [Color Sensor (TCS3200 / TCS230)](01_Module_Guides/22_TCS3200_Color_Sensor/) | Intermediate | Arduino UNO / Nano |
| 23 | [ESP32 WiFi Basics - control an LED from your phone](01_Module_Guides/23_ESP32_WiFi_Web_Server_Basics/) | Beginner | ESP32 Dev Module (DOIT ESP32 DEVKIT V1) |

### [IoT Projects (ESP32)](02_IoT_Projects/) (10)

| # | Project | Level | Board |
|---|---|---|---|
| 01 | [IoT Weather Station with Live Web Dashboard](02_IoT_Projects/01_IoT_Weather_Station/) | Beginner | ESP32 Dev Module |
| 02 | [WiFi Smart Home - 4 appliances, phone + wall switches](02_IoT_Projects/02_WiFi_Home_Automation_4_Relays/) | Intermediate | ESP32 Dev Module |
| 03 | [Blynk IoT Home Automation (control from anywhere)](02_IoT_Projects/03_Blynk_Home_Automation/) | Intermediate | ESP32 Dev Module |
| 04 | [Telegram Bot Home Control (chat with your house)](02_IoT_Projects/04_Telegram_Bot_Home_Control/) | Intermediate | ESP32 Dev Module |
| 05 | [Cloud Data Logger with ThingSpeak (graphs online)](02_IoT_Projects/05_ThingSpeak_Cloud_Data_Logger/) | Beginner | ESP32 Dev Module |
| 06 | [MQTT Smart Light + Light Sensor (industry-standard IoT)](02_IoT_Projects/06_MQTT_Smart_Light/) | Intermediate | ESP32 Dev Module |
| 07 | [IoT Smart Plant Watering System with Dashboard](02_IoT_Projects/07_IoT_Smart_Plant_Watering/) | Intermediate | ESP32 Dev Module |
| 08 | [IoT Security Alarm - Telegram alert on motion](02_IoT_Projects/08_PIR_Security_Telegram_Alert/) | Intermediate | ESP32 Dev Module |
| 09 | [IoT Air Quality Monitor (OLED + live web graph)](02_IoT_Projects/09_IoT_Air_Quality_Monitor/) | Intermediate | ESP32 Dev Module |
| 10 | [IoT Water Tank Level Monitor + Automatic Pump](02_IoT_Projects/10_IoT_Water_Tank_Monitor/) | Intermediate | ESP32 Dev Module |

### [Smart Automation](03_Smart_Automation/) (12)

| # | Project | Level | Board |
|---|---|---|---|
| 01 | [Smart Energy-Saving Street Light (LDR + PIR)](03_Smart_Automation/01_Smart_Street_Light/) | Beginner | Arduino UNO / Nano |
| 02 | [Smart Dustbin (touch-free lid + "bin full" alert)](03_Smart_Automation/02_Smart_Dustbin/) | Beginner | Arduino UNO / Nano |
| 03 | [Automatic Plant Watering System with LCD](03_Smart_Automation/03_Automatic_Plant_Watering_LCD/) | Beginner | Arduino UNO / Nano |
| 04 | [RFID Door Lock with Master Card](03_Smart_Automation/04_RFID_Door_Lock_Master_Card/) | Intermediate | Arduino UNO / Nano |
| 05 | [Keypad Password Door Lock](03_Smart_Automation/05_Keypad_Password_Door_Lock/) | Intermediate | Arduino UNO / Nano |
| 06 | [Smart Car Parking System (slot detection + auto gate)](03_Smart_Automation/06_Smart_Parking_System/) | Intermediate | Arduino UNO / Nano |
| 07 | [Automatic Touch-free Hand Sanitizer Dispenser](03_Smart_Automation/07_Automatic_Hand_Sanitizer/) | Beginner | Arduino UNO / Nano |
| 08 | [Water Level Indicator & Automatic Pump Controller](03_Smart_Automation/08_Water_Level_Controller_LCD/) | Beginner | Arduino UNO / Nano |
| 09 | [Gas Leak Safety System](03_Smart_Automation/09_Gas_Leak_Safety_System/) | Intermediate | Arduino UNO / Nano |
| 10 | [Temperature Controlled Fan (speed follows temperature)](03_Smart_Automation/10_Temperature_Controlled_Fan/) | Beginner | Arduino UNO / Nano |
| 11 | [Home Security Alarm with Exit & Entry Delay](03_Smart_Automation/11_Home_Security_Alarm/) | Intermediate | Arduino UNO / Nano |
| 12 | [Double Clap Switch (clap clap -> light on/off)](03_Smart_Automation/12_Double_Clap_Switch/) | Beginner | Arduino UNO / Nano |

### [Intelligent Systems](04_Intelligent_Systems/) (7)

| # | Project | Level | Board |
|---|---|---|---|
| 01 | [Ultrasonic Radar System (Arduino + Processing display)](04_Intelligent_Systems/01_Ultrasonic_Radar/) | Intermediate | Arduino UNO / Nano |
| 02 | [Density-Based Smart Traffic Light (4-way junction)](04_Intelligent_Systems/02_Density_Based_Traffic_Light/) | Intermediate | Arduino UNO / Nano |
| 03 | [Color Sorting Machine (with a simple "learning" step)](04_Intelligent_Systems/03_Color_Sorting_Machine/) | Advanced | Arduino UNO / Nano |
| 04 | [RFID Attendance System](04_Intelligent_Systems/04_RFID_Attendance_System/) | Advanced | Arduino UNO / Nano |
| 05 | [Smart Stick for the Visually Impaired](04_Intelligent_Systems/05_Smart_Blind_Stick/) | Intermediate | Arduino Nano (small enough to fit on a stick) |
| 06 | [Dual-Axis Solar Tracker (panel follows the sun)](04_Intelligent_Systems/06_Dual_Axis_Solar_Tracker/) | Intermediate | Arduino UNO / Nano |
| 07 | [Automatic Railway Crossing Gate](04_Intelligent_Systems/07_Automatic_Railway_Gate/) | Beginner | Arduino UNO / Nano |

---

## Getting started

1. Install the free [Arduino IDE](https://www.arduino.cc/en/software).
2. Open a project folder and its `.ino` file, **or** copy the code into a new sketch.
3. Install the libraries the project needs (table below).
4. For WiFi projects, replace `YOUR_WIFI_NAME` and `YOUR_WIFI_PASSWORD` at the top of the code.

### ESP32 board setup (one time)

1. Arduino IDE > **File > Preferences** > *Additional boards manager URLs*, paste:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. **Tools > Board > Boards Manager**, search **esp32**, install *esp32 by Espressif Systems*.
3. Select **Tools > Board > ESP32 Arduino > ESP32 Dev Module**.
4. Upload stuck on `Connecting....`? Hold the **BOOT** button on the board until uploading starts.
5. Windows doesn't see the board? Install the CP2102 or CH340 USB driver (depends on your board).

### Libraries used

Install from **Sketch > Include Library > Manage Libraries**:

| Library (Library Manager name) | Used by |
|---|---|
| DHT sensor library (Adafruit) | DHT guide, weather station, Blynk, Telegram, ThingSpeak, temperature fan |
| LiquidCrystal I2C (Frank de Brabander) | LCD guide, plant watering, door locks, parking, water level, fan, attendance |
| Adafruit SSD1306 + Adafruit GFX | OLED guide, air quality monitor |
| MFRC522 (GithubCommunity) | RFID guide, RFID door lock, attendance |
| Keypad (Mark Stanley) | Keypad guide, password door lock |
| RTClib (Adafruit) | RTC guide, attendance |
| TinyGPSPlus (Mikal Hart) | GPS guide |
| HX711 Arduino Library (Bogdan Necula) | Load cell guide |
| Adafruit NeoPixel | NeoPixel guide |
| DFRobotDFPlayerMini | MP3 guide |
| Blynk (Volodymyr Shymanskyy) | Blynk home automation |
| UniversalTelegramBot (Brian Lough) + ArduinoJson | Telegram projects |
| PubSubClient (Nick O'Leary) | MQTT smart light |
| Built in: Servo, Stepper, EEPROM, Wire, SPI, SoftwareSerial | many |
| Built in to ESP32 package: WiFi, WebServer, HTTPClient, Preferences, ESPmDNS | all ESP32 projects |

---

## Common problems

| Problem | Fix |
|---|---|
| ESP32 won't connect to WiFi | ESP32 supports **2.4 GHz only**. Check the name/password (case-sensitive) |
| Can't open the web page | Phone and ESP32 must be on the same WiFi. Use the IP printed in the Serial Monitor |
| Relay works backwards | Most relay boards are active LOW: swap `RELAY_ON` / `RELAY_OFF` |
| LCD shows nothing / only boxes | Turn the contrast screw on the back; try address `0x3F` instead of `0x27` |
| DHT shows `nan` | Wrong pin or wrong type (DHT11 vs DHT22) |
| Sensor values jump around on ESP32 | ESP32 analog pins read 0-4095 (not 0-1023). Recalibrate thresholds |
| 5 V sensor output on ESP32 | Use a voltage divider (1k/2k or 10k/20k) to bring it down to 3.3 V |
| `xxx.h: No such file or directory` | Install the library listed in the project's README |

---

## Safety

- **Mains electricity (220 V / 110 V) can kill.** All relay projects should be tested with low-voltage DC loads (LED strips, 12 V fans, DC pumps). Only connect mains appliances with a qualified electrician and a proper enclosure.
- Gas and fire projects are **school models**, not certified safety devices.
- Keep water away from electronics in plant and tank projects.

## Contributing

New projects and fixes are welcome, see [CONTRIBUTING.md](CONTRIBUTING.md). Keep each project as one self-contained sketch with the standard header (PROJECT, LEVEL, BOARD, PARTS, WIRING, HOW IT WORKS, TIPS).

## License

[MIT](LICENSE): free to use, copy and modify for school, college and personal projects.
