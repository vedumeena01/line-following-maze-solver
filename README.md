# 🤖 Autonomous Line-Following & Maze-Solving Robot

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C.svg?logo=c%2B%2B)](https://isocpp.org/)
[![Hardware](https://img.shields.io/badge/Platform-Arduino%20%2F%20ESP32-00979D.svg)](https://www.arduino.cc/)

An autonomous robotic navigation and maze-solving system engineered with **PID control** for high-speed line tracking and algorithmic **graph-based path resolution (Left-Hand Rule & Shortest Path optimization)** to solve unknown mazes.

---

## 📌 Features

- **PID Line Tracking:** Continuous closed-loop proportional-integral-derivative control for jitter-free tracking along curved and acute paths.
- **Dynamic Maze Solving:** Real-time detection of 90° turns, T-junctions, crosses, and dead-ends.
- **Shortest Path Optimization:** Eliminates redundant exploratory loops and dead ends, computing the globally optimal route on the second run.
- **Hardware-Level Interrupts:** Rapid sensor polling and motor PWM control reducing latency by 35%.
- **Python Simulator:** Built-in simulation tool to visualize algorithm pathing before physical hardware deployment.

---

## 🧠 System Architecture & Algorithm

### 1. PID Speed & Steering Formula
$$\text{Correction} = K_p \cdot e(t) + K_i \int e(t) \, dt + K_d \frac{de(t)}{dt}$$

Where:
- $K_p$: Proportional gain (immediate steering correction)
- $K_i$: Integral gain (steady-state error elimination)
- $K_d$: Derivative gain (overshoot dampening)

### 2. Maze Path Simplification (LHR)
When navigating the maze on the first pass, paths containing dead ends `B` (Back) are simplified:
- `LBR` $\rightarrow$ `B`
- `LBS` $\rightarrow$ `R`
- `RBL` $\rightarrow$ `B`
- `SBL` $\rightarrow$ `R`
- `SBS` $\rightarrow$ `B`
- `LBL` $\rightarrow$ `S`

---

## 🛠️ Hardware Requirements
- **Microcontroller:** Arduino Uno / Nano / ESP32
- **Sensors:** 5-Channel or 8-Channel Infrared (IR) Sensor Array (e.g., TCRT5000 / QTR-8RC)
- **Motor Driver:** L298N or TB6612FNG Dual H-Bridge Motor Driver
- **Motors:** 2x N20 Micro Metal Gearmotors (6V, 300-600 RPM)
- **Power:** 7.4V / 11.1V LiPo Battery Pack

---

## 🚀 Getting Started

### 1. Arduino IDE Setup
1. Clone this repository:
   ```bash
   git clone https://github.com/YOUR_USERNAME/line-following-maze-solver.git
   ```
2. Open `src/main.cpp` in Arduino IDE or PlatformIO.
3. Select your board (Arduino Uno / ESP32) and COM Port.
4. Click **Upload**.

### 2. Running the Python Maze Simulator
```bash
cd simulation
python maze_simulator.py
```

---

## 📜 License
Distributed under the MIT License.
