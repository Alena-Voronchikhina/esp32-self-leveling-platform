# ESP32 Self-Leveling Platform

A single-axis self-stabilizing platform for hands-on feedback control: an
MPU6050 IMU measures tilt, and an ESP32 drives a servo to keep the platform
level in real time. Firmware is C++ (Arduino-ESP32, Arduino IDE).

Work in progress — [LOG.md](LOG.md) tracks the build;
[ROADMAP.md](ROADMAP.md) is the milestone checklist.

## Demo

Hand-tip the servo base; the horn-mounted IMU stays near level (P-control).

**In-repo clip:** [wiring/demo_self_leveling.mp4](wiring/demo_self_leveling.mp4)

<!-- GIF/short-clip placeholder for README embeds (GitHub plays mp4 above;
     drop a GIF here when you export one):
![Self-leveling demo](wiring/demo_self_leveling.gif)
-->

**Also useful:** horn mount photo — [wiring/mount_mpu_horn.jpeg](wiring/mount_mpu_horn.jpeg) ·
breadboard — [wiring/setup_mpu6050_servo.jpeg](wiring/setup_mpu6050_servo.jpeg)

### How to record / export a short demo clip

1. Flash `src/self_leveling`, open Serial Monitor (115200), confirm `RUN` lines.
2. Mount phone or camera side-on so the horn and base tip are both visible.
3. Record **8–15 s**: 2 s still → slow hand-tip of the **base** → hold → return.
4. Trim to the leveling moment (Phone: Photos trim; desktop: `ffmpeg`).
5. Export options:
   - **Keep MP4** (already in repo): replace `wiring/demo_self_leveling.mp4`.
   - **GIF for README embed** (≈640 px wide, &lt;10 s, 8–12 fps):

```bash
ffmpeg -i wiring/demo_self_leveling.mp4 -vf "fps=10,scale=640:-1:flags=lanczos" -loop 0 wiring/demo_self_leveling.gif
```

6. Uncomment the GIF markdown above (or host the GIF and paste the URL).
7. Optional: note approximate tip angle / settle feel in [docs/tuning-log.md](docs/tuning-log.md) — only real measurements.

## Control loop

Sensor → filter → controller → motor, mapped to this repo:

```mermaid
flowchart LR
  S["Sensor<br/>MPU6050 accel<br/>self_leveling.ino"] --> F["Filter<br/>EMA TILT_SMOOTH<br/>tilt_filt_deg"]
  F --> C["Controller<br/>P-control K_P<br/>+ deadband"]
  C --> A["Actuator<br/>SG90 PWM<br/>constrain 0..180"]
  A -.->|"plant tilt"| S
```

| Box | Module / symbols |
| --- | --- |
| Sensor | `mpu6050.update()`, `getAccX/Y/Z()`, `atan2` → `tilt_x_deg` / `tilt_y_deg` |
| Filter | EMA: `TILT_SMOOTH`, `tilt_filt_deg` (complementary filter still on roadmap) |
| Controller | `K_P`, `TILT_DEADBAND_DEG`; Serial `'p'` pause |
| Actuator | `servo.write(servo_cmd_deg)` with `constrain(..., 0, 180)` |

Details: **[docs/control-loop.md](docs/control-loop.md)** ·
tuning: **[docs/tuning-log.md](docs/tuning-log.md)** ·
safety: **[docs/safety.md](docs/safety.md)**

## How it works (today vs planned)

**Shipped now**

1. Read tilt from the MPU6050 over I2C (accel gravity vector)
2. EMA-smooth the angle (`TILT_SMOOTH = 0.13`)
3. P-control with 1° deadband drives the servo (`K_P = -1.5`)
4. Tip the base by hand; horn-mounted platform stays near level

**On the roadmap** (not claimed as done): complementary filter, PID if needed,
LED + buzzer on large error, Wi-Fi CSV telemetry + Python error plots.
See [ROADMAP.md](ROADMAP.md).

## Hardware

- Freenove ESP32-WROVER
- MPU6050 accelerometer/gyroscope module
- SG90-class hobby servo
- LED + buzzer (planned alarm; not wired in firmware yet)
- Breadboard, jumper wires

Pins: [wiring/pins.md](wiring/pins.md)

## Build & flash (local)

No PlatformIO / CI toolchain is scripted in this repo ([ROADMAP.md](ROADMAP.md)
explicitly defers that). Use the Arduino IDE:

1. Install [Arduino IDE](https://www.arduino.cc/en/software) + **esp32** board
   package (Espressif).
2. Board: match your Freenove ESP32-WROVER (or close ESP32 Wrover module).
3. Libraries (Library Manager): **MPU6050_tockn**, **ESP32Servo**.
4. Open `src/self_leveling/self_leveling.ino` (or `src/mpu_axis_check` for bring-up).
5. Select the serial port, upload, open Serial Monitor at **115200** baud.
6. Expect a `reset_reason=...` line, a servo center sweep, then `RUN tilt_x=...`
   telemetry. Type `p` to pause/resume the loop.

Axis check first if the mount is new: flash `mpu_axis_check`, tip the board, confirm
which channel moves (flat chip-up: `az ~ +1 g`).

## Repo layout

- `src/self_leveling/` — main P-control firmware
- `src/mpu_axis_check/` — IMU bring-up / axis mapping
- `wiring/` — photos, demo MP4, pin notes
- `docs/` — control loop, tuning log, safety notes
- `ROADMAP.md` — milestone checklist
- `LOG.md` — build history
