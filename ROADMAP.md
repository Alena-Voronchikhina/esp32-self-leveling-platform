# Roadmap — ESP32 Self-Leveling Platform

Single-axis only. One milestone at a time.
Do not start a later checkbox until the current phase's "done when" is true.

## Now

- [x] Breadboard MPU6050, print tilt (degrees) over Serial
- [x] `wiring/pins.md` + photo once servo + IMU share a board
- [ ] Mount MPU6050 on a small platform glued to the **servo horn**
- [ ] Core loop: tilt → **P-control** → servo
  - **Done when:** tip the base by hand, platform visibly stays level

## After core levels (in order)

- [ ] Complementary filter (accel + gyro); compare noisy vs filtered on Serial
- [ ] PID only if plots show P is not enough; log settle time, overshoot, steady-state error (°)
- [ ] LED + buzzer on large tracking error (re-run Ch 7.1 only if buzzer is fuzzy)
- [ ] Wi-Fi telemetry → CSV (use Ch 32.1 / 33.1 knowledge; secrets in `wifi_secrets.h`, gitignored)
- [ ] `tools/plot_error.py` + `requirements.txt` — plots for README / tuning
- [ ] `wifi_secrets.h.example` in repo

## Polish (last)

- [ ] Refactor firmware only if needed: `config.h`, `imu`, `control`, `servo_drive`, `telemetry`
- [ ] README final pass: demo GIF, wiring photo, pin table, measured numbers
- [ ] Resume bullet with real numbers (e.g. ±N° steady-state error)

## Do not do (unless something breaks)

- PlatformIO / GitHub Actions
- Extra Freenove chapters (12–17, 19, 21.2–25, 27–31, 34–36)
- Fancy dashboard — CSV + Python plots only
- Multi-axis / new hardware purchases

## Priority reminder

OA / LeetCode is the main weekly track.
This project: ship core + filter + one plot on a short side track; polish can continue after applications start.

## End of every work block

- [ ] ROADMAP: check off anything that is actually done
- [ ] LOG: 2–3 lines only if something non-obvious happened
- [ ] Git: leave for end of day (one honest commit of the day’s work) — don’t commit mid-block unless you want a safety snapshot
