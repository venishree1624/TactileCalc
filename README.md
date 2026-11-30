# TactileCalc – ESP32-Based Physical Calculator

TactileCalc is a beginner-friendly embedded systems project that simulates a physical calculator using an ESP32 microcontroller.

The project uses push buttons for numerical input and arithmetic operations, an OLED display to show calculation results, and an RGB LED (single colour channel) for visual feedback.

## Features

- Number selection using a button-based cycling mechanism (0–9).
- Addition, subtraction, multiplication and division.
- OLED display for calculation results.
- LED blinking based on the calculated result.
- Division-by-zero error handling.

## Components Used

- ESP32 DevKit V1
- 5 Push Buttons
- SSD1306 OLED Display
- RGB LED
- 220Ω Resistor
- Jumper Wires

## Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| Number Button | 18 |
| Addition Button | 19 |
| Subtraction Button | 21 |
| Multiplication Button | 22 |
| Division Button | 23 |
| OLED SDA | 26 |
| OLED SCL | 27 |
| RGB LED (Red) | 25 |

## Technologies Used

- Embedded C/C++
- ESP32
- Arduino IDE
- Wokwi Simulator
- I2C Communication

## Simulation

The project was developed and tested using the Wokwi online electronics simulator.

[https://wokwi.com/projects/479295129489668097]

## Project Screenshots

### Initial Display
![TactileCalc Initial Display](images/tactilecalc-idle.jpeg)

### Number Selection
![Number Selection](images/number-selection.jpeg)

### Operation Selection
![Operation Selection](images/operation-selection.jpeg)

### Calculator Output
![TactileCalc Result](images/tactilecalc-result.jpeg)

## Demo Video

[Watch TactileCalc Demonstration](TactileCalc-Demo.mp4)

## Project Status

Working simulation completed. Physical hardware implementation is not yet performed.

## Learning Outcomes

This project provided hands-on learning experience in microcontroller programming, GPIO interfacing, I2C communication, push-button handling and embedded system development.
