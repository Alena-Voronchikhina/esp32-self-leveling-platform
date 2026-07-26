# Build Log — ESP32 Self-Leveling Platform

## 2026-07-25

- Learning prep (ESP32, Arduino framework): GPIO, LEDC PWM, hardware timer interrupt,
  ADC/DAC, servo control (50Hz PWM sweep + knob), I2C devices (LCD1602,
  MPU6050 accel/gyro), ultrasonic pulse timing, WS2812. Wi-Fi: STA/AP/AP+STA,
  static + DHCP IP, TCP client/server talking to a Processing desktop app.
- Repo set up. Scope: MPU6050 tilt -> complementary filter -> P/PID -> servo,
  single axis. Wi-Fi telemetry last.
- Next: breadboard MPU6050, print tilt (degrees) over Serial. Then wiring ->
  mounting -> control loop.
