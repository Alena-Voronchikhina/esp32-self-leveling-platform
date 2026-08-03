# Pin mapping: MPU6050 + SG90 servo

Media:
- Breadboard wiring: `wiring/setup_mpu6050_servo.jpeg`
- Horn mount (P-control demo): `wiring/mount_mpu_horn.jpeg`
- Leveling demo: `wiring/movement_mpu6050_servo.mp4`

## MPU6050 (I2C)
- `SDA` -> `ESP32 GPIO 13`
- `SCL` -> `ESP32 GPIO 14`
- `VCC` -> `3.3V`
- `GND` -> `GND`

## SG90-class servo
- `Signal` (orange) -> `ESP32 GPIO 25` (PWM)
- `VCC` (red) -> `5V`
- `GND` (brown) -> `GND`

## Notes
- Servo `GND` must be shared with ESP32 `GND` (breadboard ground rail).
- IMU is mounted on the servo horn (platform); tip the servo body / base to test leveling.
