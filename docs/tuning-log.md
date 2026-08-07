# Tuning log

Gains and filter settings come from firmware defaults in
[`src/self_leveling/self_leveling.ino`](../src/self_leveling/self_leveling.ino)
and from notes in [LOG.md](../LOG.md). No fabricated settle-time numbers.

## Current defaults (code)

| Symbol | Value | Role |
| --- | --- | --- |
| `CONTROL_AXIS` | `'x'` | Tip axis the servo corrects |
| `SERVO_CENTER` | `90` | Level command (deg) |
| `K_P` | `-1.5` | Proportional gain (deg servo / deg tilt); **sign chooses correction direction** |
| `TILT_DEADBAND_DEG` | `1.0` | Hold last command when `\|tilt_filt\|` is inside this band |
| `TILT_SMOOTH` | `0.13` | EMA weight on each new sample (lower = heavier filtering) |
| `LOOP_DELAY_MS` | `50` | Soft loop period (~20 Hz) |

Controller (simplified):

```
if |tilt_filt| > deadband:
  servo_cmd = constrain(SERVO_CENTER - K_P * tilt_filt, 0, 180)
else:
  keep previous servo_cmd
```

## How these were / should be chosen

From [LOG.md](../LOG.md) (2026-08-03) and in-code comments:

1. **Sign of `K_P`** — First attempt tracked the *same* direction as the tip.
   Sign was reversed (`K_P = -1.5`) so the horn moves opposite the disturbance.
2. **Magnitude of `K_P`** — Tuned by hand for visible leveling with less horn shake
   (not from Ziegler–Nichols or a logged step response yet).
3. **`TILT_SMOOTH = 0.13`** — EMA damping to reduce shake from noisy accel tilt.
   Accel-only tilt is vibration-sensitive; complementary filter is the next roadmap step.
4. **`TILT_DEADBAND_DEG = 1.0`** — Ignore small near-level error so the servo does not chatter.
5. **`LOOP_DELAY_MS = 50`** — Simple rate limit while the loop is still soft-timed
   (`delay`); not a hardware timer ISR yet.

### Suggested procedure (when you re-tune)

1. Confirm axis with `src/mpu_axis_check` (flat table reference in that sketch).
2. Set `K_P` near zero, increase |gain| until the platform corrects under a slow hand tip.
3. If the horn oscillates: lower `|K_P|` and/or `TILT_SMOOTH`, or widen the deadband slightly.
4. After complementary filter lands: compare raw vs filtered on Serial, then revisit gain.
5. Only add I/D terms if P + filter cannot meet settle / overshoot goals ([ROADMAP.md](../ROADMAP.md)).

## Before / after stabilization metrics

Fill this table from Serial captures or future CSV telemetry. Values marked
**unknown** are not in the repo or log today — do not invent them.

| Metric | Before (open / untuned) | After (`K_P=-1.5`, EMA `0.13`, deadband `1°`) | Source |
| --- | --- | --- | --- |
| Steady-state error (°) | unknown | unknown (deadband implies ≤ ~1° hold band by design) | code deadband; no logged SSE |
| Settle time (s) | unknown | unknown | not measured yet |
| Overshoot (°) | unknown | unknown | not measured yet |
| Flat-table IMU bias (bring-up) | — | ~0.5° x, ~-3° y | [LOG.md](../LOG.md) 2026-07-27 |
| Qualitative demo | — | Hand-tip base; horn-mounted IMU stays near level | `wiring/demo_self_leveling.mp4` |

### Capture template (copy into LOG when you measure)

```
Date:
Firmware commit:
Disturbance: hand tip of base / step approx ___°
Settle time (to within 2°): ___ s
Peak overshoot: ___ °
Steady-state |error| after 5 s: ___ °
Notes (shake, saturation, pause used):
```

Serial line to scrape while tuning (printed every loop):

```
RUN|PAUSED  tilt_x=...  tilt_y=...  filt=...  cmd=...
```
