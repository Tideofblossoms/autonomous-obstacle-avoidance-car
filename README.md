# ESP32 自主避障小车 | Autonomous Obstacle-Avoidance Car

这辆双轮小车用 VL53L0X 测量前方距离，通过 TB6612FNG 控制左右轮。A 组采用固定右转策略，用作后续避障策略的对照。

**当前进度**  实验 18、19 已通过台架测试。实验 20 已验证按钮启停和串口状态切换。装车后马达供电仍在排查，轮向、负载下的停车距离和右转角度尚未验证。

## 从这里开始

- [实验 20 主程序](20_chassis/20_chassis.ino) · [操作说明](20_chassis/README.md) · [实车检查表](20_chassis/Checklist.html)
- [实验日志与程序索引](实验日志.md) · [测距校准数据](14_distance_calibration/Bench_Test_01/Readings.csv)
- [双马达测试](18_dual_motor/18_dual_motor.ino) · [测距联动测试](19_sensor_motor/19_sensor_motor.ino) · [台架检查表](Bench_18_19.html)

用 Arduino IDE 打开对应目录中的同名 .ino。选择 Adafruit Feather ESP32 V2，使用 Arduino-ESP32 3.3.12 和 Pololu VL53L0X 1.3.1，串口设为 115200。HTML 检查表下载后在本地浏览器打开。原始照片、截图和视频保存在本地，日志中的相关链接需要本地文件。

## 实验 20 接线与测试

| 模块 | Feather GPIO |
| --- | --- |
| 左轮 A · PWMA / AIN1 / AIN2 | 27 / 25 / 26 |
| 右轮 B · PWMB / BIN1 / BIN2 | 4 / 19 / 21 |
| STBY | 33 |
| VL53L0X · SDA / SCL | 22 / 20 |
| 启停按钮 | 14 与 GND，内部上拉 |

上传时断开马达电池。驱动板 VCC 接 3V，VM 接独立马达电源，所有地线共地。首次带电测试先架空两轮。断电后再调整接线。

自动模式要求有效距离至少 22 cm 才能启动。前进至 20 cm 以内时停车，等待 300 ms，仅驱动左轮右转。停车后等待至少 300 ms 并获取新读数，达到 22 cm 才恢复前进。测距失效会结束本轮。初始 PWM 为 40%，右转 400 ms，单轮实验最长 15 秒，实际角度待校准。
