# 2. Smart Exoskeleton Monitoring System

Monitors a temperature sensor and two switches, and shows both on an LCD. A multiplexer lets the two signals share one Arduino pin. The system was built in three steps.

| Step | Sketch | What it adds |
|---|---|---|
| 1 | [`1_temperature_leds`](1_temperature_leds) | Temperature sensor with a red and a blue LED for high and low limits |
| 2 | [`2_temperature_and_button`](2_temperature_and_button) | A button that turns a green LED on and off |
| 3 | [`3_monitoring_system`](3_monitoring_system) | Multiplexer, AND gate and LCD |

## Final system

![Wiring diagram](images/wiring_diagram.jpg)

- The two switches go through an AND gate (74HC08), so it is on only when both are closed.
- The LM35 and the AND gate connect to a multiplexer (74HC4052). Pins 3 and 4 select which one is read on `A0`.
- The LCD updates only when the temperature changes by more than 0.5 °C or the gate changes state.
- Temperatures outside 0–100 °C show an error.

## Photos

| Step 1 | Step 2 | Step 3 |
|---|---|---|
| ![Step 1](images/1_temperature_leds.jpg) | ![Step 2](images/2_temperature_and_button.jpg) | ![Step 3](images/3_monitoring_system.jpg) |
