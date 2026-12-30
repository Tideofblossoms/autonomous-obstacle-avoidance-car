# Experiment 13 · VL53L0X distance check

The sensor read high in all 15 observations. At a nominal 20 cm, every reading exceeded the 20 cm stop threshold.

## Bench measurements

The Feather ESP32 V2 reported distances over USB. A tape measure provided the reference for a stationary box target. All values are in cm. Signed error equals the mean reading minus the reference. Spread is the largest reading minus the smallest.

| Reference | Trial 1 | Trial 2 | Trial 3 | Mean | Signed error | Spread |
|---:|---:|---:|---:|---:|---:|---:|
| 10 | 10.9 | 11.0 | 11.3 | 11.07 | +1.07 | 0.4 |
| 20 | 21.3 | 21.4 | 21.8 | 21.50 | +1.50 | 0.5 |
| 22 | 23.9 | 23.7 | 23.8 | 23.80 | +1.80 | 0.2 |
| 30 | 33.0 | 32.8 | 33.2 | 33.00 | +3.00 | 0.4 |
| 50 | 53.7 | 54.0 | 53.8 | 53.83 | +3.83 | 0.3 |

Mean absolute error across the 15 readings was 2.24 cm. Absolute error increased across these five positions. Relative error did not increase consistently. Three readings per position describe short-term variation only. The photos document placement but cannot establish exact alignment.

## Cross-check at 50 cm

The serial screenshot shows 53.8, 54.3, 54.9, 53.7, 54.7, 53.6, 53.6, 54.0, 53.8, 54.6, 53.7 and 53.8 cm. Their mean is 54.04 cm. All three reported values appear in the screenshot, though the recorded sequence is not visible as one consecutive block. The two summaries are kept separate because samples may overlap.

## Implications for the car

Under Experiment 12 logic, a moving car would remain in FORWARD for each of the three 20 cm readings. At 22 cm, all three readings would allow a stopped car to resume. These are predictions from the recorded data. No vehicle motion was tested here.

Repeat at 19, 20, 21, 22 and 23 cm with a fixed sensor and flat target. Record 10 consecutive readings at each position. Reposition the target for a separate validation run before applying a correction.

## Evidence

[01 Zero alignment](01_Zero_alignment.jpg)

[02 Target 20cm](02_Target_20cm.jpg)

[03 Overview](03_Overview.jpg)

[04 Target 22cm](04_Target_22cm.jpg)

[05 Target 50cm](05_Target_50cm.jpg)

[06 Serial 50cm](06_Serial_50cm.png)

[Original measurements](Original_measurements.txt)
