# Webots-ESP8266 UDP Bridge

Real-time synchronization between a Webots robot simulation and ESP8266 hardware via UDP. This project allows you to control a simulated robot in Webots using your keyboard while simultaneously sending locomotion commands to an ESP8266-based physical robot (or motor driver).

## Features
- **Keyboard Control**: Use arrow keys in Webots for navigation.
- **Low-Latency UDP**: Commands are mirrored to the ESP8266 instantly.
- **Safety Watchdog**: Both the simulation and firmware include safety stops if the connection is interrupted.

## Project Structure
- `firmware/esp8266_udp_motor/`: Arduino (.ino) code for the ESP8266.
- `simulation/controllers/udp_controller/`: Python controller for Webots.

## Setup Instructions

### 1. ESP8266 Hardware
- Connect your motor driver (L298N/L293D) to the ESP8266 using the pins defined in the `.ino` file.
- Open `firmware/esp8266_udp_motor/esp8266_udp_motor.ino` in Arduino IDE.
- Update `ssid` and `password` with your WiFi credentials.
- Upload the code and note the ESP's IP address from the Serial Monitor.

### 2. Webots Simulation
- Create a robot in Webots with two rotational motors named `left_motor` and `right_motor`.
- Set the robot's controller to `udp_controller`.
- Open `simulation/controllers/udp_controller/udp_controller.py`.
- Update `ESP_IP` with the IP address retrieved in the previous step.

## Controls
- **Up Arrow**: Move Forward
- **Down Arrow**: Move Backward
- **Left Arrow**: Turn Left
- **Right Arrow**: Turn Right
- **No Key**: Stop
