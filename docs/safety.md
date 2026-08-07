# Safety / failure handling

Notes tied to the current single-sketch architecture in
[`src/self_leveling/self_leveling.ino`](../src/self_leveling/self_leveling.ino).
Where firmware does not handle a failure yet, this doc states that honestly and
lists a small recommended path that fits the existing loop.

## Sensor dropouts

**In code today:** The loop always calls `mpu6050.update()` and trusts
`getAccX/Y/Z()`. There is no I2C ACK check, timeout, or accel-magnitude sanity
gate. A disconnected or wedged IMU will keep feeding bad tilt into the P-loop.

**Related bring-up:** `src/mpu_axis_check` prints raw accel/gyro so a dead bus
shows up as stuck/zero readings during bench check — not a runtime guard.

**Recommended handling (fits this sketch):**

1. After reading `ax, ay, az`, compute `amag = sqrt(ax²+ay²+az²)`.
2. If `amag` is outside a plausible gravity band (e.g. not near 1 g ± margin),
   treat the sample as bad: keep `tilt_filt_deg` and `servo_cmd_deg` unchanged
   (or command `SERVO_CENTER` after N consecutive bad samples).
3. Optionally print `SENSOR_BAD` on Serial for the tuning log.

A lightweight stub for this lives in `self_leveling.ino` as
`accelSamplePlausible()` / `bad_sample_streak` (hold-last-command on dropout).

## Actuator saturation

**In code today:** Servo command is hard-clamped:

```cpp
servo_cmd_deg =
    constrain((int)(SERVO_CENTER - K_P * tilt_filt_deg), 0, 180);
```

Travel limits are also exercised at boot (`0 → 90 → 180 → SERVO_CENTER`).

**What this means:** Large tilt or high `|K_P|` can pin the horn at 0° or 180°.
The controller does not unwind an integrator (P-only), so classic integral windup
is not present — but a saturated command still means the plant cannot reject
further disturbance in that direction.

**Recommended handling:**

- Log when `servo_cmd_deg` hits `0` or `180` (future CSV column).
- Keep `|K_P|` and mechanical throw matched so normal hand-tips stay off the rail.
- If PID is added later, freeze or back-calculate the integral while saturated.

## Brownout / power behavior

**In code today:** No application-level brownout hook, brownout detector config,
or `esp_reset_reason()` check. Servo is powered from **5V**, IMU from **3.3V**,
with shared GND ([wiring/pins.md](../wiring/pins.md)).

**Hardware reality (bench, not claimed in firmware):** Hobby servos can draw
stall current that dips a weak USB/5V rail; the ESP32 may reset or glitch I2C
if the supply sags. This project has not logged brownout events yet.

**Recommended handling:**

1. Power the servo from a supply that can handle stall current; keep ESP32 GND
   common with servo GND (already required in pin notes).
2. On boot, print reset reason once (`esp_reset_reason()`) so serial captures
   distinguish power resets from intentional reloads.
3. After unexpected reset, re-run the existing center sweep only if safe for the
   mount; otherwise attach and go straight to `SERVO_CENTER`.
4. Optional later: LED/buzzer alarm path from the roadmap for persistent large
   tracking error (orthogonal to brownout, but useful when power recovers into
   a tipped platform).

A boot-time reset-reason print stub is included in `self_leveling.ino` when
building with Arduino-ESP32 (`esp_system.h`).

## Operator pause (benign fail-safe)

**In code today:** Serial `'p'` / `'P'` toggles `paused`. While paused, the loop
still updates/filters tilt and prints telemetry, but does **not** call a new
control update — last `servo_cmd_deg` is left as-is (no continuous `servo.write`
while paused). Useful for safe inspection without unplugging.
