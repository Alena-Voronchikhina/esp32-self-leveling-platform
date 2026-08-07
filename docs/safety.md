# Safety / failure handling

Notes tied to the current single-sketch architecture in
[`src/self_leveling/self_leveling.ino`](../src/self_leveling/self_leveling.ino).
Where firmware does not handle a failure yet, this doc states that honestly and
lists a small recommended path that fits the existing loop.

## Sensor dropouts

**In code today:** After `mpu6050.update()`, `accelSamplePlausible(ax, ay, az)`
rejects samples whose accel magnitude is outside `[ACC_MAG_MIN_G, ACC_MAG_MAX_G]`
(0.4–1.6 g). On a bad sample the loop holds `tilt_filt_deg` / `servo_cmd_deg`
(early `return`); after `BAD_SAMPLE_HOLD_N` consecutive failures it prints
`SENSOR_BAD`. There is still no low-level I2C ACK/timeout API — this is a
signal-plausibility gate, not a bus-error driver.

**Related bring-up:** `src/mpu_axis_check` prints raw accel/gyro so a dead bus
shows up as stuck/zero readings during bench check.

**Further hardening (optional):**

1. Command `SERVO_CENTER` (or detach) after a longer bad-sample streak.
2. Add Wire/I2C timeout if the board package exposes one for this bus.
3. Log a CSV flag once Wi-Fi telemetry lands on the roadmap.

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

**In code today:** Boot prints `reset_reason=...` via `esp_reset_reason()` /
`resetReasonStr()` (`esp_system.h`), including `ESP_RST_BROWNOUT`. There is no
custom brownout-detector threshold config or post-brownout recovery policy
beyond the normal setup (servo sweep → center). Servo is powered from **5V**,
IMU from **3.3V**, with shared GND ([wiring/pins.md](../wiring/pins.md)).

**Hardware reality (bench, not claimed as measured):** Hobby servos can draw
stall current that dips a weak USB/5V rail; the ESP32 may reset or glitch I2C
if the supply sags. This project has not logged brownout events yet.

**Recommended handling:**

1. Power the servo from a supply that can handle stall current; keep ESP32 GND
   common with servo GND (already required in pin notes).
2. Use the boot `reset_reason` line in Serial captures to distinguish power
   resets (`BROWNOUT` / `POWERON`) from intentional reloads (`SW`).
3. After unexpected reset, re-run the existing center sweep only if safe for the
   mount; otherwise attach and go straight to `SERVO_CENTER`.
4. Optional later: LED/buzzer alarm path from the roadmap for persistent large
   tracking error (orthogonal to brownout, but useful when power recovers into
   a tipped platform).

## Operator pause (benign fail-safe)

**In code today:** Serial `'p'` / `'P'` toggles `paused`. While paused, the loop
still updates/filters tilt and prints telemetry, but does **not** call a new
control update — last `servo_cmd_deg` is left as-is (no continuous `servo.write`
while paused). Useful for safe inspection without unplugging.
