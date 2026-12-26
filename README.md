# Line-Following Robot and Maze Path Simulator

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C.svg?logo=c%2B%2B)](https://isocpp.org/)
[![Hardware](https://img.shields.io/badge/Platform-Arduino-00979D.svg)](https://www.arduino.cc/)

Arduino firmware for a line-following robot with PID steering, and a small Python program that shows how a recorded maze path is shortened.

## Features

- **PID line tracking (C++):** reads 5 IR sensors, works out the error and adjusts the speed of both motors.
- **Finish detection:** stops when all 5 sensors see the line.
- **Path simplification:** removes dead ends from a left-hand-rule path.
- **Python simulator:** runs the simplification on a sample path without any hardware.

## How it works

**Steering**

$$\text{Correction} = K_p \cdot e + K_i \sum e + K_d \cdot \Delta e$$

The current gains are `Kp = 25`, `Ki = 0` and `Kd = 15`, so it runs as a PD controller. Tune them for your robot.

**Path simplification** (`B` means the robot turned back from a dead end)

| Recorded | Becomes |
| :---: | :---: |
| `LBR` | `B` |
| `LBS` | `R` |
| `RBL` | `B` |
| `SBL` | `R` |
| `SBS` | `B` |
| `LBL` | `S` |

## Hardware

- Arduino Uno or Nano
- 5-channel IR sensor array
- L298N or TB6612FNG motor driver
- 2 DC gear motors and a battery pack

## Getting started

```bash
git clone https://github.com/vedumeena01/line-following-maze-solver.git
cd line-following-maze-solver
python simulation/maze_simulator.py
```

For the robot, open `src/main.cpp` in PlatformIO or the Arduino IDE, select your board and port, then upload.

## Current limitations

The firmware does not detect junctions or record turns yet, so maze solving currently runs only in the simulator.

## License

[MIT](LICENSE)
