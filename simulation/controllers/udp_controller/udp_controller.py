"""
Keyboard-controlled Webots robot with UDP mirroring to ESP8266
Arrow keys:
  ↑ Forward
  ↓ Backward
  ← Turn Left
  → Turn Right
"""

from controller import Robot, Keyboard
import socket

# ---------------- CONSTANTS ----------------
BASE_SPEED = 4.0    # rad/s
TURN_SPEED = 3.0    # rad/s

# ---------------- UDP SETUP ----------------
ESP_IP = "10.123.119.241"   # <-- YOUR ESP8266 IP
ESP_PORT = 4210

udp_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

def send_udp(cmd):
    try:
        udp_socket.sendto(cmd.encode(), (ESP_IP, ESP_PORT))
    except:
        pass  # ignore network hiccups

# ---------------- ROBOT INIT ----------------
robot = Robot()
timestep = int(robot.getBasicTimeStep())

# ---------------- KEYBOARD INIT ----------------
keyboard = Keyboard()
keyboard.enable(timestep)

# ---------------- MOTOR INIT ----------------
left_motor = robot.getDevice("left_motor")
right_motor = robot.getDevice("right_motor")

# Safety check (prevents NoneType crash)
if left_motor is None or right_motor is None:
    print("❌ ERROR: Motors not found.")
    print("Check motor names in .wbt file: left_motor, right_motor")
    exit(1)

# Velocity control mode
left_motor.setPosition(float('inf'))
right_motor.setPosition(float('inf'))

left_motor.setVelocity(0.0)
right_motor.setVelocity(0.0)

print("✅ Keyboard + UDP control active")
print("Use arrow keys to move the robot")

# ---------------- MAIN LOOP ----------------
while robot.step(timestep) != -1:
    key = keyboard.getKey()

    left_speed = 0.0
    right_speed = 0.0

    if key == Keyboard.UP:
        # Forward
        left_speed = BASE_SPEED
        right_speed = BASE_SPEED
        send_udp("F")

    elif key == Keyboard.DOWN:
        # Backward
        left_speed = -BASE_SPEED
        right_speed = -BASE_SPEED
        send_udp("B")

    elif key == Keyboard.LEFT:
        # Turn left
        left_speed = -TURN_SPEED
        right_speed = TURN_SPEED
        send_udp("L")

    elif key == Keyboard.RIGHT:
        # Turn right
        left_speed = TURN_SPEED
        right_speed = -TURN_SPEED
        send_udp("R")

    else:
        # Stop
        left_speed = 0.0
        right_speed = 0.0
        send_udp("S")

    left_motor.setVelocity(left_speed)
    right_motor.setVelocity(right_speed)
