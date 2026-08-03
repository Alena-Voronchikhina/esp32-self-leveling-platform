/*
 * MPU6050 bring-up / axis check (no servo)
 * Tip the board and confirm which accel/gyro/tilt channels move.
 */
#include <MPU6050_tockn.h>
#include <Wire.h>
#include <math.h>

#define SDA_PIN 13
#define SCL_PIN 14
#define SAMPLE_MS 500
#define HEADER_EVERY_N 15

MPU6050 mpu6050(Wire);
unsigned int sample_count = 0;

static void printHeader() {
  Serial.println();
  Serial.println("    ax     ay     az  |     gx     gy     gz  |  tilt_x  tilt_y");
  Serial.println("  ----   ----   ----  |  -----  -----  -----  |  ------  ------");
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);

  Serial.println("mpu_axis_check");
  Serial.println("flat chip-up reference: az ~ +1 g, ax/ay ~ 0");
  printHeader();
}

void loop() {
  mpu6050.update();

  const float ax = mpu6050.getAccX();
  const float ay = mpu6050.getAccY();
  const float az = mpu6050.getAccZ();
  const float gx = mpu6050.getGyroX();
  const float gy = mpu6050.getGyroY();
  const float gz = mpu6050.getGyroZ();
  const float tilt_x_deg = atan2(ay, az) * 180.0f / PI;
  const float tilt_y_deg =
      atan2(-ax, sqrtf(ay * ay + az * az)) * 180.0f / PI;

  if (sample_count > 0 && sample_count % HEADER_EVERY_N == 0) {
    printHeader();
  }

  Serial.printf("%6.2f %6.2f %6.2f  | %6.1f %6.1f %6.1f  | %7.1f %7.1f\n",
                ax, ay, az, gx, gy, gz, tilt_x_deg, tilt_y_deg);
  sample_count++;
  delay(SAMPLE_MS);
}
