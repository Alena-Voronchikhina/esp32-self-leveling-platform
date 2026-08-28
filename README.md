# ESP32 Self-Leveling Platform

A work-in-progress single-axis platform that uses an MPU6050 and an ESP32 to
drive a servo toward level. The firmware is C++ for Arduino-ESP32 and is built
with the Arduino IDE.

## Demo

[![Open the 13-second self-leveling demo](wiring/mount_mpu_horn.jpeg)](wiring/demo_self_leveling.mp4)

**[Watch the self-leveling demo (MP4)](wiring/demo_self_leveling.mp4)**

The demo shows the current P-controlled prototype responding while the base is
tilted by hand. It is a qualitative hardware demo, not a measured performance
test.

## Current implementation

1. Read MPU6050 accelerometer data over I2C
2. Compute single-axis tilt from the gravity vector
3. Smooth the tilt estimate with an exponential moving average (EMA)
4. Apply proportional control outside a 1° deadband
5. Send the constrained command to an SG90-class servo over PWM
6. Repeat after a 50 ms delay (approximately 20 Hz, excluding execution time)

The firmware prints raw tilt, filtered tilt, and servo command data over Serial.
Typing `p` pauses or resumes control.

## Status and scope

Implemented on `main`: breadboard wiring, horn-mounted MPU6050,
accelerometer-based tilt, EMA smoothing, P-control, deadband, Serial output,
and PWM servo actuation.

Planned but not yet implemented: complementary accelerometer/gyroscope
filtering, PID, measured settle time/overshoot/steady-state error, LED/buzzer
alerts, Wi-Fi telemetry, CSV logging, and Python plots. See
[ROADMAP.md](ROADMAP.md) for the milestone order and [LOG.md](LOG.md) for the
build history.

## Hardware and wiring

- Freenove ESP32-WROVER
- MPU6050 accelerometer/gyroscope module
- SG90-class hobby servo
- Breadboard and jumper wires

The MPU6050 uses GPIO 13/14 for I2C, and the servo signal uses GPIO 25. See
[wiring/pins.md](wiring/pins.md) for the complete pin mapping and wiring notes.

## Run the firmware

1. Install the ESP32 Arduino core, `MPU6050_tockn`, and `ESP32Servo` in the
   Arduino IDE.
2. Open `src/self_leveling/self_leveling.ino`.
3. Select the matching ESP32-WROVER board and upload the sketch.
4. Open Serial Monitor at 115200 baud to inspect tilt and servo commands.

## Repository layout

- `src/` — Arduino firmware and hardware checks
- `wiring/` — demo, wiring photos, and pin notes
- `ROADMAP.md` — ordered implementation milestones
- `LOG.md` — build history
