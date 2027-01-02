# ESP32 Autonomous Obstacle-Avoidance Car

Can a two-wheel robot avoid successive obstacles by always turning right? **In all three recorded tabletop trials, the car completed two consecutive avoidance cycles.** Each time, it approached an obstacle, stopped, turned right and resumed forward motion.

[Group A firmware (V3)](20_turn_v3/20_turn_v3.ino) · [Experiment report and exhibit script](20_turn_v3/Group_A_Report.md) · [Experiment log](实验日志.md)

## Group A trials

The car uses a forward-facing VL53L0X distance sensor and a TB6612FNG dual motor driver. A computer supplied USB power to the Feather ESP32 V2, and four AA batteries powered the motors. The fixed right turn provides a baseline for testing other strategies.

Each video link opens the original MP4. Times are approximate offsets from the start of the recording.

| Recording | First right turn | Second right turn | Complete cycles |
| --- | --- | --- | --- |
| [Trial 01](20_turn_v3/Video_Review/A20_Trial_01.mp4) | 3.3–5.8 s | 7.4–9.8 s | 2 |
| [Trial 02](20_turn_v3/Video_Review/A20_Trial_02.mp4) | 3.8–6.2 s | 7.7–10.1 s | 2 |
| [Trial 03](20_turn_v3/Video_Review/A20_Trial_03.mp4) | 3.2–5.6 s | 7.1–9.5 s | 2 |

The count includes six complete cycles. In Trial 01, the operator stepped into the car's path before the third turn. Trials 02 and 03 ended near the edge of the desk, before the footage could confirm that the car resumed driving after the third turn.

The turns looked close to 90°. The controller sets the turn duration, so surface friction, battery charge and tension on the USB cable can affect the angle. Exact stopping distances, turn angles and performance on independent battery power remain unmeasured.

## Wiring

| Component | Feather GPIO |
| --- | --- |
| Left motor A · PWMA / AIN1 / AIN2 | 27 / 25 / 26 |
| Right motor B · PWMB / BIN1 / BIN2 | 4 / 19 / 21 |
| STBY | 33 |
| VL53L0X · SDA / SCL | 22 / 20 |
| Start/stop button | 14 to GND, internal pull-up |

Disconnect all power before changing the wiring. Connect the driver's VCC to the Feather's 3V pin and VM to the separate motor supply. Connect all grounds together. Keep the motor battery disconnected during upload. Raise both wheels for the first powered test.

## Run V3

1. Open [20_turn_v3.ino](20_turn_v3/20_turn_v3.ino) in the Arduino IDE. Select **Adafruit Feather ESP32 V2**. The tested setup uses Arduino-ESP32 3.3.12 and the Pololu VL53L0X library 1.3.1. Upload the sketch and open the Serial Monitor at 115200 baud.
2. Set up a flat course away from edges. Leave room on the right for the car to turn. The front sensor cannot check side clearance.
3. Wait at least 3 seconds after a reset or stop. Check that the monitor shows `OK` and a corrected distance of at least 22 cm. Press the button once, or send `A` followed by `G` within 10 seconds. The car waits about 1 second before moving.
4. Press the button again or send `0` to stop. Send `?` to check the current state. Each automatic run has a 15-second limit.

## Control sequence

| Phase | Controller action |
| --- | --- |
| Approach | Stop when the corrected distance reaches 20 cm or less. |
| Turn right | Wait at least 300 ms for a fresh reading, then drive only the left wheel at 40% PWM duty for up to 2400 ms. |
| Recheck | Stop for at least 300 ms and take a fresh reading. Resume at 22 cm or more. Otherwise, end the run. |

### If a turn ends early

Check `target`, `elapsed` and `end` in the serial log's `TURN` line. The controller stops if a raw reading falls outside 109–540 mm or if 350 ms pass without a valid update. During calibration, an invalid reading of 8190 mm ended a planned 1300 ms turn after just 500 ms.

## Earlier experiments and data

- [Early chassis sketch](20_chassis/20_chassis.ino) · [Turn timing diagnostics](20_turn_check/20_turn_check.ino) · [Early test instructions](20_chassis/README.md) · [Chassis checklist](20_chassis/Checklist.html)
- [Experiment log and sketch index](实验日志.md) · [Distance calibration data](14_distance_calibration/Bench_Test_01/Readings.csv)
- [Dual motor test](18_dual_motor/18_dual_motor.ino) · [Sensor and motor test](19_sensor_motor/19_sensor_motor.ino) · [Bench checklist](Bench_18_19.html)

Download the HTML checklists and open them in a browser. All three Group A videos are public. Some photos, screenshots and videos referenced in earlier log entries are stored locally.

## Next experiment

Group B will compare the available space on the left and right before choosing a direction. After replacing the breadboard and power supply, I plan to rerun Group A on the updated hardware. I will then compare completion rates, collisions and elapsed times for both strategies on mirrored courses.
