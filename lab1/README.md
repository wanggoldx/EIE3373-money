# EIE3373 Lab 1 - Introduction to AVR Programming

## Overview

Lab 1 introduces basic AVR microcontroller programming using the ATmega328P (Arduino Uno). Students learn fundamental concepts of GPIO (General Purpose Input/Output) manipulation, including LED control and button input reading.

## Target Hardware

- **Microcontroller**: ATmega328P (Arduino Uno)
- **Clock Frequency**: 16 MHz

## Subprojects

### Lab1A - Basic LED Control

#### Lab1Aa7 (Lab1A)
**Purpose**: Basic GPIO output - turn on LED continuously

**Functionality**:
- Configures PORTD as output (`DDRD = 0xFF`)
- Sets PORTD to `0x55` (alternating LEDs on)
- LEDs remain on indefinitely

**Key Code**:
```c
DDRD = 0xFF;      // Configure PORTD as output
PORTD = 0x55;     // Output pattern to PORTD
```

#### Lab1Aa8 (Lab1Aa8)
**Purpose**: LED blinking using software delay loops

**Functionality**:
- Configures PORTD as output
- Toggles PORTD between `0x55` and `0xAA` with delays
- Creates blinking LED pattern

**Key Code**:
```c
PORTD = 0x55;     // First pattern
// Software delay loops
PORTD = 0xAA;     // Second pattern (inverted)
```

---

### Lab1B - Button Input and LED Control

#### Lab1B1
**Purpose**: Read button input and control LED output

**Functionality**:
- Configures PORTB as input (`DDRB = 0x00`)
- Configures PORTD as output
- Enables pull-up resistor on PB0 (`PORTB = 0x01`)
- Reads button state from PB0 and outputs to all PORTD LEDs

**Hardware Connections**:
- Input: PB0 (button with pull-up resistor)
- Output: PORTD (8 LEDs)

**Key Code**:
```c
DDRB = 0x00;           // PORTB as input
DDRD = 0xFF;           // PORTD as output
PORTB = 0x01;          // Enable pull-up on PB0

if (PINB & (1<<0))     // Check button state
    PORTD = 0xFF;      // LED on
else
    PORTD = 0x00;      // LED off
```

#### Lab1B2
**Purpose**: Toggle button with state memory and debounce delay

**Functionality**:
- Uses a state variable to remember toggle state
- Adds delay to prevent button bounce issues
- Button press toggles LED on/off

**Key Code**:
```c
unsigned char state = 0;
// Toggle logic
if ((PINB & (1<<0)) && (state == 0))
    state = 1;
else if ((PINB & (1<<0)) && (state == 1))
    state = 0;
// Debounce delay
for(i=0; i<4000; i++)
    for(j=0; j<500; j++);
```

---

## Setup and Running

### Hardware Requirements
- Arduino Uno (ATmega328P)
- 8 LEDs (optional, built-in Arduino LED can be used)
- Push button
- Breadboard and connecting wires

### Software Requirements
- Atmel Studio 7 or AVR-GCC toolchain
- AVRDUDE for programming

### Programming Steps
1. Open the project in Atmel Studio (`.atsln` file)
2. Build the project (F7)
3. Connect Arduino Uno via USB
4. Program the microcontroller using AVRDUDE or Atmel Studio programmer

### Example Programming Command
```bash
avrdude -c arduino -p m328p -U flash:w:project.hex:i
```

## Key Concepts Learned

1. **Data Direction Register (DDR)**: Configures pins as input or output
2. **PORT Register**: Writes output values to pins
3. **PIN Register**: Reads input values from pins
4. **Pull-up Resistors**: Internal pull-ups for button inputs
5. **Bitwise Operations**: Using `&`, `|`, `^`, `<<` for bit manipulation

## References

- ATmega328P Datasheet
- AVR GCC Library Documentation
- Arduino Uno Pinout Diagram
