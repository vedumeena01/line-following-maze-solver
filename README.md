<div align="center">

<a href="#try-it"><picture><source media="(max-width: 640px)" srcset=".github/assets/banner-mobile.svg"><img src=".github/assets/banner.svg" width="100%" alt="Maze Solver: a line-following robot with PID steering, plus a maze path simplifier"></picture></a>

<a href="#try-it"><img src=".github/assets/btn-run.svg" width="160" alt="Try it"></a>
<a href="#wiring"><img src=".github/assets/btn-wiring.svg" width="160" alt="Wiring"></a>
<a href="#limitations"><img src=".github/assets/btn-limits.svg" width="160" alt="Limitations"></a>

Arduino firmware that keeps a robot on a black line, and a small Python program that turns a wandering maze run into the short route.

<img src="https://img.shields.io/badge/Arduino-161F2D?style=flat-square&logo=arduino&logoColor=DCE9F7" height="24" alt="Arduino"> <img src="https://img.shields.io/badge/C%2B%2B-161F2D?style=flat-square&logo=cplusplus&logoColor=DCE9F7" height="24" alt="C++"> <img src="https://img.shields.io/badge/Python-161F2D?style=flat-square&logo=python&logoColor=DCE9F7" height="24" alt="Python">

</div>

## How it steers

<div align="center">

<a href="#how-it-steers"><picture><source media="(max-width: 640px)" srcset=".github/assets/flow-mobile.svg"><img src=".github/assets/flow.svg" width="100%" alt="Five infrared sensors measure how far the line is from the centre, PID turns the error into a correction, and the motors change speed"></picture></a>

</div>

$$\text{Correction} = K_p \cdot e + K_i \sum e + K_d \cdot \Delta e$$

The gains are `Kp = 25`, `Ki = 0` and `Kd = 15`, so it runs as a PD controller. Tune them for your robot. When all five sensors see the line, the robot stops.

## Try it

The path simplifier runs without any hardware:

```bash
git clone https://github.com/vedumeena01/line-following-maze-solver.git
cd line-following-maze-solver
python simulation/maze_simulator.py
```

<div align="center">

<img src=".github/assets/terminal.svg" width="700" alt="Terminal recording: the path L B L S L B R S is shortened to S B">

</div>

### How a path gets shorter

`L`, `S` and `R` are turns. `B` means the robot hit a dead end and turned back. Each dead end, with the turns around it, is replaced by the turn that would have avoided it:

| Recorded | Becomes |
| :-: | :-: |
| `LBR` | `B` |
| `LBS` | `R` |
| `RBL` | `B` |
| `SBL` | `R` |
| `SBS` | `B` |
| `LBL` | `S` |

## Wiring

You need an Arduino Uno or Nano, a 5-channel IR sensor array, an L298N or TB6612FNG motor driver, two DC gear motors and a battery pack.

| Part | Arduino pins |
| :-- | :-- |
| IR sensors, 1 to 5 | `A0` to `A4` |
| Left motor: speed, forward, reverse | `5`, `6`, `7` |
| Right motor: forward, reverse, speed | `8`, `9`, `10` |

Open [`src/main.cpp`](src/main.cpp) in PlatformIO or the Arduino IDE, select your board and port, then upload.

## Limitations

The firmware does not detect junctions or record turns yet. For now, maze solving works only in the simulator.

## License

Released under the [MIT License](LICENSE).

<div align="center">

<a href="https://github.com/vedumeena01"><img src=".github/assets/footer.svg" width="100%" alt="More projects by Vedprakash Meena"></a>

Built by [Vedprakash Meena](https://github.com/vedumeena01) &nbsp;·&nbsp; [Portfolio](https://vedumeena01.github.io) &nbsp;·&nbsp; [LinkedIn](https://linkedin.com/in/vedprakash-meena-58a427309)

</div>
