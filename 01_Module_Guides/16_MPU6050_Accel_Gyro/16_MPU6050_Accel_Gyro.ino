/*
  ============================================================
  PROJECT : MPU6050 Accelerometer + Gyroscope (tilt angles)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano / ESP32
  ============================================================
  ABOUT
    Reads acceleration and rotation, then calculates pitch and
    roll angles. Used in gesture control, self-balancing robots
    and drones. No extra library needed.

  PARTS
    - Arduino UNO
    - MPU6050 (GY-521 module)

  WIRING
    MPU6050 VCC -> 5V
    MPU6050 GND -> GND
    MPU6050 SDA -> A4   (GPIO21 on ESP32)
    MPU6050 SCL -> A5   (GPIO22 on ESP32)

  LIBRARIES
    - Wire (built in)

  HOW IT WORKS
    1. Register 0x6B = 0 wakes the chip up.
    2. 14 bytes from register 0x3B: accel XYZ, temperature, gyro XYZ.
    3. Pitch/roll come from the direction of gravity (atan2).

  TIPS
    - Accelerometer: 16384 = 1 g.  Gyro: 131 = 1 degree per second.
    - Use Serial Plotter (Tools menu) to see nice live graphs.
  ============================================================
*/

#include <Wire.h>

#define MPU_ADDR 0x68

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
}

void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14);

  int16_t ax = read16(), ay = read16(), az = read16();
  int16_t temp = read16();
  int16_t gx = read16(), gy = read16(), gz = read16();

  float pitch = atan2(-(float)ax, sqrt((float)ay * ay + (float)az * az)) * RAD_TO_DEG;
  float roll  = atan2((float)ay, (float)az) * RAD_TO_DEG;
  float tempC = temp / 340.0 + 36.53;

  Serial.print("Pitch:"); Serial.print(pitch);
  Serial.print(" Roll:");  Serial.print(roll);
  Serial.print(" GyroX:"); Serial.print(gx / 131.0);
  Serial.print(" GyroY:"); Serial.print(gy / 131.0);
  Serial.print(" GyroZ:"); Serial.print(gz / 131.0);
  Serial.print(" Temp:");  Serial.println(tempC);
  delay(100);
}

int16_t read16() {
  uint8_t high = Wire.read();
  uint8_t low  = Wire.read();
  return (int16_t)((high << 8) | low);
}
