# ESP32 Self-Leveling Platform

A single-axis self-stabilizing platform I'm building to get hands-on with
feedback control: an MPU6050 IMU measures tilt, and an ESP32 drives a servo
to keep the platform level in real time. Firmware is C++ (Arduino-ESP32,
built with the Arduino IDE).

Work in progress — [LOG.md](LOG.md) tracks the build;
[ROADMAP.md](ROADMAP.md) is the milestone checklist.

## How it works

1. Read tilt from the MPU6050 over I2C
2. Fuse accelerometer + gyro with a complementary filter to get a stable angle
3. A control loop (P first, then PID) computes the servo correction
4. The servo drives the platform back to level
5. LED + buzzer alarm if tilt error stays above threshold
6. Telemetry streams over Wi-Fi, logged to CSV; a Python script plots tracking
   error for tuning

Target: holds level under hand-tilt, with measured settle time, overshoot,
and steady-state error.

## Hardware

- Freenove ESP32-WROVER
- MPU6050 accelerometer/gyroscope module
- SG90-class hobby servo
- LED + buzzer (error alarm)
- Breadboard, jumper wires

## Repo layout

- `src/` — firmware
- `wiring/` — wiring photos and pin notes
- `ROADMAP.md` — what to build next (in order)
- `LOG.md` — build history
