# EIE3373 Lab 2 - Timer Programming

## Overview

Lab 2 introduces AVR timer/counter programming. Students learn to use Timer0 in both Normal mode and CTC (Clear Timer on Compare) mode to generate precise delays and control LED blinking without using software delay loops.

## Target Hardware

- **Microcontroller**: ATmega328P (Arduino Uno)
- **Clock Frequency**: 16 MHz
- **Prescaler**: 1024 (configured via TCCR0B = 0x05)

## Subprojects

### Lab2A - Timer Basic Operations

#### Lab2A1
**Purpose**: LED toggle using Timer0 in Normal mode

**Functionality**:
- Uses Timer0 Normal mode with 1024 prescaler
- Toggles PORTB.0 LED on each timer overflow
- Demonstrates polling method (waiting for TOV0 flag)

**Timer Configuration**:
```c
TCCR0A = 0x00;           // Normal mode
TCCR0B = 0x05;           // 1024 prescaler
TCNT0 = 0;                // Initial counter value
// Wait for overflow: while ((TIFR0 & (1<<TOV0)) == 0);
```

**Timing Calculation**:
- Timer overflow every: 256 ticks × 1024 = 262,144 clock cycles
- At 16 MHz: ~16.4ms per overflow
- 60 iterations: ~1 second delay

---

#### Lab2A2
**Purpose**: LED toggle using Timer0 in CTC mode

**Functionality**:
- Uses Timer0 CTC mode (compare match)
- Toggles PORTB.0 LED on each OCR0A match
- More precise timing than Normal mode

**Timer Configuration**:
```c
OCR0A = 0xFF;            // Compare match value
TCCR0A = 0x02;           // CTC mode
TCCR0B = 0x05;           // 1024 prescaler
// Wait for OCF0A: while ((TIFR0 & (1<<OCF0A)) == 0);
```

---

### Lab2B - Traffic Light Controller

#### Lab2B1
**Purpose**: Traffic light system using Timer0 Normal mode

**Functionality**:
- Controls 3 sets of traffic lights:
  - Light 3 (Car): PB0(Red), PB1(Yellow), PB2(Green)
  - Light 2 (Car): PB3(Red), PB4(Yellow), PB5(Green)
  - Light 1 (Pedestrian): PC4(Red), PC5(Green)
- Implements full traffic light cycle with timing
- Uses `delay()` function for general delays
- Uses `oneeightsec()` for 1.8-second intervals

**Timing Functions**:
```c
void delay(unsigned int k)      // ~1 second delay
void oneeightsec(unsigned int k) // 1.8 second delay
```

**Traffic Light Sequence**:
1. Pedestrian Red + Cars Green (Light 3): 5 seconds
2. Pedestrian Red + Cars Yellow: 1 second
3. Pedestrian Red + Light 2 Green: 1 second
4. All Red: 1 second
5. Pedestrian Green + Light 3 Red: 5 seconds
6. Pedestrian Green flashing + Light 3 Yellow: 1.8 seconds
7. Return to start

---

#### Lab2B2
**Purpose**: Traffic light system using Timer0 CTC mode

**Functionality**:
- Same as Lab2B1 but using CTC mode for timing
- More precise timing control
- Uses OCR0A for compare match

**Key Difference from Lab2B1**:
```c
// Normal mode (Lab2B1)
TCCR0A = 0x00;
while ((TIFR0 & (1<<TOV0)) == 0);

// CTC mode (Lab2B2)
TCCR0A = 0x02;
while ((TIFR0 & (1<<OCF0A)) == 0);
```

---

### Lab2C
**Purpose**: External counter using Timer0 CTC mode

**Functionality**:
- Uses Timer0 as external counter
- Counts external pulses on T0 pin (PD4)
- Toggles PC0 LED on each compare match
- Demonstrates counter mode operation

**Configuration**:
```c
DDRD = 0x00;              // PD4 as input (T0)
DDRC = 0xFF;              // PC0 as output

TCCR0A = 0x02;            // CTC mode
TCCR0B = 0x06;            // External clock on T0 pin
OCR0A = 0x02;             // Count 2 pulses
```

---

## Setup and Running

### Hardware Requirements
- Arduino Uno (ATmega328P)
- LEDs (8 for PORTB, 8 for PORTC)
- Push button (for Lab2C)
- Breadboard and connecting wires

### Software Requirements
- Atmel Studio 7 or AVR-GCC toolchain
- AVRDUDE for programming

### Programming Steps
1. Open the project in Atmel Studio (`.atsln` file)
2. Build the project (F7)
3. Connect Arduino Uno via USB
4. Program the microcontroller

---

## Key Concepts Learned

1. **Timer/Counter Basics**: Understanding timer registers (TCNT, OCR, TCCR)
2. **Normal Mode**: Timer counts from 0 to 255, overflows on reach 256
3. **CTC Mode**: Timer resets when it matches OCR value
4. **Prescaler**: Timer clock divider (1, 8, 64, 256, 1024)
5. **Timer Interrupts vs Polling**: Waiting for flags vs interrupt-driven
6. **External Counter Mode**: Using T0 pin for external pulse counting

## Timing Formulas

### Normal Mode
```
Overflow Time = (256 - TCNT0) × Prescaler / F_CPU
```

### CTC Mode
```
Compare Match Time = (OCR0A + 1) × Prescaler / F_CPU
```

### Example Calculations (16 MHz, 1024 prescaler)
- Normal mode overflow: 256 × 1024 / 16,000,000 = 16.384 ms
- CTC mode (OCR0A=255): 256 × 1024 / 16,000,000 = 16.384 ms

## References

- ATmega328P Datasheet (Timer0 section)
- AVR GCC Library Documentation
- Atmel Studio 7
