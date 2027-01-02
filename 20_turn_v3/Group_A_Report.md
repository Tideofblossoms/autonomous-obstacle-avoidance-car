# Group A | Can a fixed right turn support repeated obstacle avoidance?

## Research question

Can a two-wheel robot stop, turn right and resume travel twice in one tabletop run using only a forward-facing distance sensor to detect obstacles? Group A establishes a baseline for a future comparison with a strategy that chooses between left and right.

## Method

I used a Feather ESP32 V2, a VL53L0X distance sensor, a TB6612FNG dual motor driver and two geared motors. USB powered the controller, and four AA batteries supplied the motors. I tested the car on a desk mat with obstacles ahead and to the right.

The [V3 controller](20_turn_v3.ino) commands a stop when the corrected reading reaches 20 cm or less. After a 300 ms pause, it drives only the left wheel at 40% PWM duty for up to 2.4 s. It stops again and checks the new direction. A fresh, valid reading of at least 22 cm allows forward travel. Invalid readings can interrupt the maneuver.

## Calibration

An early 1.3 s turn ended after 0.5 s. The serial log showed an out-of-range reading of 8190 mm. I adjusted the placement of the target so the sensor could keep detecting a surface during the turn. With a 2.0 s setting, video suggested roughly 75 degrees. Assuming a roughly constant turning speed, I estimated the time for a quarter turn as 2.0 s × (90° / 75°) = 2.4 s. Four calibration runs at the new setting looked close to a quarter turn. These observations were separate from the recorded trials below.

## Video results

I counted a cycle when the car approached an obstacle, visibly paused, turned right and moved forward again. Times below are approximate offsets from the start of each clip.

| Recording | First turn | Second turn | Completed cycles |
|---|---|---|---|
| [01](Video_Review/A20_Trial_01.mp4) | 3.3–5.8 s | 7.4–9.8 s | 2 |
| [02](Video_Review/A20_Trial_02.mp4) | 3.8–6.2 s | 7.7–10.1 s | 2 |
| [03](Video_Review/A20_Trial_03.mp4) | 3.2–5.6 s | 7.1–9.5 s | 2 |

The car completed two consecutive cycles in each of the three recordings, for six cycles in total. I excluded the third turn in each clip. In trial 01 I entered the path. In trials 02 and 03 the car approached the edge of the work surface and the clips did not confirm renewed travel after the third turn.

## Interpretation and next test

The fixed rule produced repeatable behavior in this layout. All three runs used the same desk mat. The recordings do not establish a general success rate, exact stopping distance or precise yaw. USB cable tension may have affected motion. The fixed rule cannot choose an open left route when the right side is blocked.

For Group B, I plan to compare left and right clearance before turning. After any hardware changes, I will rerun Group A on the same updated chassis and power supply. I will test both strategies on matched, mirrored courses and compare course completions, collisions and completion times with a common time limit.

## Exhibit script | About 45 seconds

Watch what happens just after the first turn. The car pauses, checks the distance again and starts moving. That restart is how I know it completed the cycle.

I programmed the car to turn right every time it detects an obstacle. At first it barely turned. The log showed that a planned 1.3-second turn stopped after half a second when the sensor returned an invalid reading. Once I adjusted the setup, I could calibrate the turn.

In three recorded runs, the car completed two cycles each time. Now imagine the open path is on the left. Would checking both sides help the car finish more courses? That is my next experiment.
