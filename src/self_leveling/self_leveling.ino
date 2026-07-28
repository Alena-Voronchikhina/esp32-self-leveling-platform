// Self-leveling platform - ESP32-WROVER + MPU6050
// Arduino-ESP32 3.0.x, MPU6050_tockn
#include <MPU6050_tockn.h>
#include <Wire.h>
#include <math.h>
#include <ESP32Servo.h>

#define SDA_PIN 13
#define SCL_PIN 14

// SG90-style servo signal pin (PWM-capable), with shared GND and 5V power.
#define SERVO_PIN 25

MPU6050 mpu6050(Wire);

Servo servo;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  mpu6050.begin();

  // Skip gyro offset calib for now — tilt from accel only this milestone
  Serial.println("MPU6050 ready — tilt_x / tilt_y in degrees");

  // One-time servo sanity sweep so we can verify the wiring before controlling later.
  servo.attach(SERVO_PIN);
  Serial.println("Servo sanity sweep...");
  servo.write(0);
  delay(600);
  servo.write(90);
  delay(600);
  servo.write(180);
  delay(600);
  servo.write(90);
  Serial.println("Servo sweep done.");
}

void loop() {
  mpu6050.update();

  float ax = mpu6050.getAccX();
  float ay = mpu6050.getAccY();
  float az = mpu6050.getAccZ();

  // Accel-only tilt (noisy; complementary filter comes later)
  float tilt_x = atan2(ay, az) * 180.0 / PI;                        // deg
  float tilt_y = atan2(-ax, sqrt(ay * ay + az * az)) * 180.0 / PI;  // deg

  Serial.print("tilt_x=");
  Serial.print(tilt_x, 1);
  Serial.print("  tilt_y=");
  Serial.println(tilt_y, 1);

  // ~10 Hz — easy to read in Serial Monitor
  delay(100);
}
