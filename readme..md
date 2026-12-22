# Smart Traffic Monitoring and Real-Time Congestion Alert System

Prototype firmware, sensor verification sketches, and a Termux traffic simulation dashboard based on the mini project report by Team Twin Victus (KPR Institute of Engineering and Technology).

## Repository Files
- `ir_sensor_test.ino` — Standalone test sketch for 4 IR obstacle sensors (`D2`–`D5`) with debouncing and pulse counting.
- `ultrasonic_sensor_test.ino` — Standalone test sketch for HC-SR04 (`TRIG=D6`, `ECHO=D7`) with timeout and distance calculation.
- `smart_traffic_nano.ino` — Main Arduino Nano firmware (density windowing, obstruction hold detection, serial telemetry, `EVENT:PHONE01/02/03` handling, 16x2 I2C LCD, LED, and buzzer priority alerts).
- `termux_traffic_sim.py` — Termux Python simulator for testing density levels, obstructions, simulated phone reports, and optional USB serial event forwarding.

## Pin Assignment (Arduino Nano)
| Component | Nano Pin | Notes |
| --- | --- | --- |
| IR Sensors (Roads 1–4) | `D2`, `D3`, `D4`, `D5` | Digital input (adjust `IR_ACTIVE_LOW` if needed) |
| HC-SR04 Trigger / Echo | `D6` / `D7` | Digital output / input |
| Alert LED | `D8` | Use current-limiting resistor |
| Buzzer | `D9` | Digital/PWM output |
| 16x2 I2C LCD | `A4` (SDA), `A5` (SCL) | Default address `0x27` (or `0x3F`) |
| Laptop / Termux Link | USB Serial | `9600` baud |

## Traffic Density & Alert Priority
- **Density (per window):** `0–2` = LOW, `3–5` = MEDIUM, `6+` = HIGH.
- **Priority Order:** `EMERGENCY (PHONE03)` > `OBSTRUCTION (HC-SR04 hold / PHONE02)` > `CONGESTION (HIGH)` > `TRAFFIC EVENT (PHONE01)` > `NORMAL`.

## Quick Start
1. **Verify hardware:** Flash `ir_sensor_test.ino` and `ultrasonic_sensor_test.ino` first; check output at `9600` baud in Serial Monitor.
2. **Flash firmware:** Install `LiquidCrystal_I2C` in Arduino IDE, then upload `smart_traffic_nano.ino`.
3. **Run Termux simulation:**
   ```bash
   pkg update && pkg install python -y
   python termux_traffic_sim.py