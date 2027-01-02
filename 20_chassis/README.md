# Experiment 20 - Fixed right turn

This early sketch uses 1300 ms. For the recorded tabletop trials, use [V3](../20_turn_v3/20_turn_v3.ino) with the [current instructions](../README.md).

Upload 20_chassis.ino to Adafruit Feather ESP32 V2 with motor power disconnected. Keep the Lab 19 wiring. Connect the normally open pushbutton from GPIO14 to GND with all power off. Power up with the button released. Do not feed the AA pack into the Feather. Verify the motor supply, secure wiring, common ground and a reachable power cutoff before powered trials.

At 115200 baud wait at least 3 seconds after reset or stop. Aim at a flat target about 30 cm away. Check that the corrected range is OK. Send A and then one command within 10 seconds.

| Command | Action |
| --- | --- |
| 1 / 2 / 3 | Left only / right only / both for up to 1 second |
| 4 | Left wheel only for TURN_MS (1300 ms) |
| G | Automatic trial with 1 second start delay and 15 second overall limit |
| 0 | Stop or cancel without arming |
| ? | Report state |
| X | Simulate missing readings during a run, including the stale timeout |

The button starts an automatic trial directly from idle, or cancels an armed or active trial. Stop the trial before adjusting the car. Use the physical power cutoff if a software stop fails.

First raise both wheels. Test 1, 2, 3 and 4 separately. Confirm that each driven wheel moves toward the nose at its top. Outputs 0, 1, 2 and 3 mean commanded off, left, right and both. The controller cannot sense actual wheel motion.

In automatic mode, start at >=22 cm, stop driving at <=20 cm, settle for 300 ms and turn right using the left wheel. After turning, wait at least 300 ms for a new sample. Resume at >=22 cm or end the trial. Invalid samples or 350 ms without fresh data end the trial. Raw readings outside 109 to 540 mm are invalid, including distant targets. Use a controlled course with a clear right side. The front sensor cannot check side clearance.

Record loaded stopping clearance and actual turn angle before independent trials. Adjust TURN_MS only after measuring. The 40 percent duty and turn time are starting values. Record the settings and unsuccessful attempts in Checklist.html.
