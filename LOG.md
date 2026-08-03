# Build Log — ESP32 Self-Leveling Platform

## 2026-07-25

- Learning prep (ESP32, Arduino framework): GPIO, LEDC PWM, hardware timer interrupt,
ADC/DAC, servo control (50Hz PWM sweep + knob), I2C devices (LCD1602,
MPU6050 accel/gyro), ultrasonic pulse timing, WS2812. Wi-Fi: STA/AP/AP+STA,
static + DHCP IP, TCP client/server talking to a Processing desktop app.
- Repo set up. Scope: MPU6050 tilt -> complementary filter -> P/PID -> servo,
single axis. Wi-Fi telemetry last.

## 2026-07-27

- Added ROADMAP.md (milestone checklist; “what’s next” lives there, not in this log).
- MPU6050 on breadboard (SDA 13, SCL 14); `src/self_leveling` prints accel tilt over Serial.
Board flat/horizontal on table: ~0.5° x, ~-3° y. Tip forward → y up; back → y down;
left → x down; right → x up.

## 2026-07-28

- Boot-time servo test: wired SG90-style servo to 5V/GND and signal on GPIO 25; about 90° rotation starting from center -> right -> center -> left -> center.
- Saved current shared-board setup photo as `wiring/setup_mpu6050_servo.jpeg`; documented pins in `wiring/pins.md`.

## 2026-08-03

- Mounted MPU6050 on servo horn (servo body on its side); single-axis P-control on `tilt_x`.
  Photo: `wiring/mount_mpu_horn.jpeg`. Demo: `wiring/movement_mpu6050_servo.mp4`.
- Reversed `K_P` sign to fix same-direction tracking. Tuned for less horn shake: `K_P=-1.5`, EMA `0.13`, and a `1.0°` deadband so the servo ignores small near-level error. Serial `p` pauses the loop.

