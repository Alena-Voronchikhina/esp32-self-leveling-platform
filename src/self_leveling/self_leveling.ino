/*
 * Single-axis self-leveling platform
 * ESP32-WROVER + MPU6050 (I2C) + SG90 servo (PWM)
 *
 * Control: proportional on accelerometer tilt, EMA-smoothed, with deadband.
 * Tip the servo body; the horn-mounted IMU should stay near level.
 *
 * Safety stubs (see docs/safety.md):
 *   - reject implausible accel samples (I2C/sensor dropout) and hold last command
 *   - print esp_reset_reason() once at boot (brownout / power diagnostics)
 */
#include <MPU6050_tockn.h>
#include <Wire.h>
#include <math.h>
#include <ESP32Servo.h>
#include <esp_system.h>

#define SDA_PIN 13
#define SCL_PIN 14
#define SERVO_PIN 25

#define CONTROL_AXIS 'x'       // tip axis that the servo corrects ('x' or 'y')
#define SERVO_CENTER 90        // deg
#define K_P -1.5f              // deg servo / deg tilt; sign sets correction direction
#define TILT_DEADBAND_DEG 1.0f // hold command when |tilt| is within this band
#define TILT_SMOOTH 0.13f      // EMA weight on new sample (lower = heavier filtering)
#define LOOP_DELAY_MS 50

// Accel magnitude gate (g). Gravity ~1 g; far outside => dropout / glitch.
#define ACC_MAG_MIN_G 0.4f
#define ACC_MAG_MAX_G 1.6f
#define BAD_SAMPLE_HOLD_N 3 // consecutive bad samples before Serial warning

MPU6050 mpu6050(Wire);
Servo servo;

float tilt_filt_deg = 0.0f;
int servo_cmd_deg = SERVO_CENTER;
bool paused = false;
unsigned int bad_sample_streak = 0;

static bool accelSamplePlausible(float ax, float ay, float az) {
  const float amag = sqrtf(ax * ax + ay * ay + az * az);
  return (amag >= ACC_MAG_MIN_G) && (amag <= ACC_MAG_MAX_G);
}

static const char *resetReasonStr(esp_reset_reason_t r) {
  switch (r) {
    case ESP_RST_POWERON:
      return "POWERON";
    case ESP_RST_SW:
      return "SW";
    case ESP_RST_PANIC:
      return "PANIC";
    case ESP_RST_INT_WDT:
      return "INT_WDT";
    case ESP_RST_TASK_WDT:
      return "TASK_WDT";
    case ESP_RST_WDT:
      return "WDT";
    case ESP_RST_BROWNOUT:
      return "BROWNOUT";
    case ESP_RST_SDIO:
      return "SDIO";
    default:
      return "OTHER";
  }
}

void setup() {
  Serial.begin(115200);
  Serial.print("self_leveling: reset_reason=");
  Serial.println(resetReasonStr(esp_reset_reason()));

  Wire.begin(SDA_PIN, SCL_PIN);
  mpu6050.begin();

  Serial.println("self_leveling: P-control on accel tilt");
  Serial.println("serial: type p to pause/resume");

  servo.attach(SERVO_PIN);
  servo.write(0);
  delay(600);
  servo.write(90);
  delay(600);
  servo.write(180);
  delay(600);
  servo.write(SERVO_CENTER);
  servo_cmd_deg = SERVO_CENTER;
}

void loop() {
  if (Serial.available() > 0) {
    const char c = Serial.read();
    if (c == 'p' || c == 'P') {
      paused = !paused;
      Serial.println(paused ? "PAUSED" : "RUNNING");
    }
  }

  mpu6050.update();

  const float ax = mpu6050.getAccX();
  const float ay = mpu6050.getAccY();
  const float az = mpu6050.getAccZ();

  // Sensor dropout / glitch: hold filter + last servo command
  if (!accelSamplePlausible(ax, ay, az)) {
    bad_sample_streak++;
    if (bad_sample_streak == BAD_SAMPLE_HOLD_N) {
      Serial.println("SENSOR_BAD: accel magnitude out of range; holding command");
    }
    delay(LOOP_DELAY_MS);
    return;
  }
  bad_sample_streak = 0;

  // Pitch/roll from gravity vector (accel only; gyro fusion comes later)
  const float tilt_x_deg = atan2(ay, az) * 180.0f / PI;
  const float tilt_y_deg =
      atan2(-ax, sqrtf(ay * ay + az * az)) * 180.0f / PI;
  const float tilt_deg = (CONTROL_AXIS == 'y') ? tilt_y_deg : tilt_x_deg;

  tilt_filt_deg =
      (1.0f - TILT_SMOOTH) * tilt_filt_deg + TILT_SMOOTH * tilt_deg;

  if (!paused) {
    if (fabsf(tilt_filt_deg) > TILT_DEADBAND_DEG) {
      // Actuator saturation: hard clamp to servo travel [0, 180]
      servo_cmd_deg =
          constrain((int)(SERVO_CENTER - K_P * tilt_filt_deg), 0, 180);
    }
    servo.write(servo_cmd_deg);
  }

  Serial.print(paused ? "PAUSED  " : "RUN     ");
  Serial.print("tilt_x=");
  Serial.print(tilt_x_deg, 1);
  Serial.print("  tilt_y=");
  Serial.print(tilt_y_deg, 1);
  Serial.print("  filt=");
  Serial.print(tilt_filt_deg, 1);
  Serial.print("  cmd=");
  Serial.println(servo_cmd_deg);

  delay(LOOP_DELAY_MS);
}
