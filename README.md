# Arduino Robots

A collection of Arduino code for several robots, including competition robots and experimental ones.

## Projects

| File | Description |
|------|-------------|
| `Fast_Trucker_OG.ino` | Line-following robot using 9 IR sensors with PID control. It has to carry 4 ping-pong balls while running. |
| `Past_line.ino` | Older run sequences from earlier versions of the Fast Trucker (uses the same functions as `Fast_Trucker_OG.ino`). |
| `maze_smc25.ino` | Code for a small maze-solving robot that uses IR distance sensors. Supports left-wall and right-wall following. |
| `IR_PID.ino` | Base code for a line-following robot using 7 IR sensors with PID control. |
| `Light_PID.ino` | Base code for a line-following robot using light sensors with PID control. |
| `functin_car.ino` | A multifunction car with many attached devices (ESP32 + Blynk). |

## Hardware
- POP-X2 board (Arduino)
- ESP32 (for `functin_car.ino`)
- IR sensors, light sensors, distance sensors

## Libraries
- `popx2.h`, `gp2d120.h`, `Wire.h`
- `BlynkSimpleEsp32.h`, `WiFi.h`

## Usage
- **Fast_Trucker_OG / IR_PID:** press the OK button to start.
- **maze_smc25:** use the knob to select the mode (run left / run right / sensor display), then press OK.
- **functin_car:** set your own WiFi name, password and Blynk token in the code before uploading.
