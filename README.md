# EIE3373 - Microcontroller Systems (AVR)

## Course Overview

This course introduces microcontroller systems using the AVR family, specifically the ATmega328P (Arduino Uno). Students learn embedded systems programming, GPIO operations, and microcontroller fundamentals.

## Topics Covered

- AVR microcontroller architecture
- GPIO (General Purpose Input/Output) programming
- LED control and indicators
- Button input and debouncing
- Timer and counter operations
- Interrupt handling
- Serial communication (UART)
- Analog-to-digital conversion (ADC)
- Pulse Width Modulation (PWM)

## Labs

### Lab 1: Introduction to AVR Programming
- Basic GPIO output (LED control)
- Button input reading
- Pull-up resistors
- Bitwise operations

### Lab 2-5: Progressive AVR Projects
- Timer/counter operations
- Interrupt-based programming
- Serial communication
- ADC and sensors
- PWM motor control

## Learning Objectives

By the end of this course, students will be able to:
1. Program AVR microcontrollers in C
2. Interface input/output devices
3. Implement interrupt-driven systems
4. Use timers and PWM for control
5. Debug embedded systems

## Hardware

- **Microcontroller**: ATmega328P (Arduino Uno)
- **Clock Frequency**: 16 MHz
- **I/O Pins**: 23 digital I/O pins
- **ADC**: 10-bit, 6 channels
- **PWM**: 6 channels

## Software Requirements

- Atmel Studio 7 or AVR-GCC toolchain
- AVRDUDE for programming
- Arduino IDE (for reference)

## Key Concepts

| Concept | Description |
|---------|-------------|
| DDR | Data Direction Register (input/output config) |
| PORT | Output register for writing pin values |
| PIN | Input register for reading pin values |
| Pull-up | Internal resistors for button inputs |
| Timer/Counter | Hardware timing and counting |
| Interrupt | Event-driven programming |
| PWM | Pulse Width Modulation for motor control |
| UART | Serial communication protocol |
| ADC | Analog-to-digital conversion |

## Setup

1. Open project in Atmel Studio
2. Build project (F7)
3. Connect Arduino Uno via USB
4. Program using AVRDUDE or Atmel Studio programmer

Example programming command:
```bash
avrdude -c arduino -p m328p -U flash:w:project.hex:i
```