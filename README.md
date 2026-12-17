# Hermes Exoskeleton Projects

Arduino projects by Dimitra Prapa for the Hermes team, December 2024. They build up from a single sensor to a small monitoring system for an exoskeleton.

**Language:** C++ (Arduino) · **Board:** Arduino Uno

| Project | What it does | Parts |
|---|---|---|
| [0. Obstacle detection](0-obstacle-detection) | Beeps faster as an obstacle gets closer | HC-SR04, buzzer |
| [1. I2C LCD and logic gates](1-i2c-lcd-and-logic-gates) | Shows text and the result of an AND gate on an LCD | I2C LCD, 2 buttons |
| [2. Exoskeleton monitoring](2-exoskeleton-monitoring) | Reads temperature and two switches through one analog pin | LM35, 74HC4052, 74HC08, I2C LCD |

## Running a project

1. Open the `.ino` file in the Arduino IDE.
2. For projects that use the LCD, install the **LiquidCrystal I2C** library.
3. Wire the circuit as shown in the project's folder, select **Arduino Uno** and upload.
