# Control loop — module map

Single-axis leveling as implemented today in
[`src/self_leveling/self_leveling.ino`](../src/self_leveling/self_leveling.ino).
Bring-up / axis mapping lives in
[`src/mpu_axis_check/mpu_axis_check.ino`](../src/mpu_axis_check/mpu_axis_check.ino).

## Pipeline (current firmware)

```mermaid
flowchart LR
  S["Sensor<br/>MPU6050 accel"] --> F["Filter<br/>EMA"]
  F --> C["Controller<br/>P + deadband"]
  C --> A["Actuator<br/>SG90 PWM"]
  A -.->|"platform tilt<br/>(plant)"| S
```

| Stage | What runs | File / symbols |
| --- | --- | --- |
| Sensor | I2C read via `MPU6050_tockn`; gravity tilt from accel | `mpu6050.update()`, `getAccX/Y/Z()`; `tilt_x_deg` / `tilt_y_deg` via `atan2` |
| Axis select | Choose tip axis the servo corrects | `#define CONTROL_AXIS 'x'` → `tilt_deg` |
| Filter | Exponential moving average (not complementary yet) | `TILT_SMOOTH`, `tilt_filt_deg` |
| Controller | Proportional + deadband; pause via Serial `'p'` | `K_P`, `TILT_DEADBAND_DEG`, `paused` |
| Actuator | Servo command clamped to travel | `servo_cmd_deg`, `constrain(..., 0, 180)`, `servo.write()` |
| Timing | Soft loop rate | `LOOP_DELAY_MS` (50 ms ≈ 20 Hz) |

## Planned stages (not in firmware yet)

From [ROADMAP.md](../ROADMAP.md):

| Stage | Status | Intended home |
| --- | --- | --- |
| Complementary filter (accel + gyro) | Planned | Same sketch, replace / precede EMA |
| Full PID | Only if P is not enough | Same controller block; log settle / overshoot / SSE |
| LED + buzzer on large error | Planned | After PID decision |
| Wi-Fi telemetry → CSV + `tools/plot_error.py` | Planned | New telemetry path |

## Plant / hardware notes

- IMU is mounted on the **servo horn** (see `wiring/mount_mpu_horn.jpeg` and [wiring/pins.md](../wiring/pins.md)).
- Tip the **servo body / base**; the horn-mounted IMU should stay near level.
- Pins: SDA `13`, SCL `14`, servo PWM `25` (matches `#define`s in firmware).

## Related docs

- [Tuning log](tuning-log.md) — gains, filter weight, metrics template
- [Safety / failure handling](safety.md) — dropouts, saturation, power
