# EIE3373 Lab 3 - Interrupt Programming

## Overview

Lab 3 introduces AVR interrupt programming. Students learn to use timer interrupts for precise timing and external interrupts for button input, enabling event-driven programming without continuous polling.

## Target Hardware

- **Microcontroller**: ATmega328P (Arduino Uno)
- **Clock Frequency**: 16 MHz

## Subprojects

### Lab3A - Timer Interrupts

**Purpose**: Traffic light controller using Timer0 and Timer1 interrupts

**Functionality**:
- Uses Timer0 in CTC mode for counter interrupt (PC0 toggle)
- Uses Timer1 in CTC mode for main timing (0.1s intervals)
- Implements traffic light state machine in main loop
- Demonstrates interrupt-driven timing vs polling

**Timer Configuration**:

Timer0 (Counter):
```c
TCNT0 = 0x00;
OCR0A = 0x02;
TCCR0A = 0x02;        // CTC mode
TCCR0B = 0x06;        // External clock
TIMSK0 = 1<<OCIE0A;   // Enable compare match interrupt
```

Timer1 (Main Timer):
```c
TCNT1 = 0x00;
OCR1A = 6250;         // 0.1 second (16MHz/256/6250)
TCCR1A = 0x00;        // CTC mode
TCCR1B = 0x0C;        // 1:256 prescaler
TIMSK1 = 1<<OCIE1A;   // Enable compare match interrupt
```

**Traffic Light States** (160 stages = 16 seconds cycle):
- 0-50: Pedestrian Red, Light 3 Green (5s)
- 50-60: Pedestrian Red, Light 3 Yellow (1s)
- 60-70: Pedestrian Red, Light 2 Green (1s)
- 70-80: All Red (1s)
- 80-130: Pedestrian Green, Light 2 Red (5s)
- 130-140: Pedestrian Green Flashing (1s)
- 140-150: Pedestrian Red, Light 3 Yellow (1s)
- 150-160: Pedestrian Red, Light 2 Yellow (1s)

**ISR Handlers**:
```c
ISR(TIMER1_COMPA_vect)  // Main timing interrupt
ISR(TIMER0_COMPA_vect)  // Counter toggle interrupt
```

---

### Lab3B - External Interrupt (INT0)

**Purpose**: Traffic light with external button interrupt

**Functionality**:
- Uses Timer1 for traffic light timing (same as Lab3A)
- Uses external interrupt INT0 (PD2) for button input
- Button press toggles PC0 LED (requires 3 presses to toggle)
- Demonstrates external interrupt handling

**External Interrupt Configuration**:
```c
EICRA = 0x03;        // Falling edge trigger
EIMSK = 0x01;        // Enable INT0
```

**ISR Handler**:
```c
ISR(INT0_vect) {
    button_press++;
    if (button_press == 3) {
        // Toggle PC0 LED
        button_press = 0;
    }
}
```

---

### Lab3C - External Interrupt Start/Stop

**Purpose**: Traffic light with on/off control via external interrupt

**Functionality**:
- Uses Timer1 for traffic light timing
- Uses external interrupt INT1 (PD3) for system control
- Button press toggles system on/off
- When off, all LEDs are cleared
- Demonstrates interrupt-based system control

**External Interrupt Configuration**:
```c
EICRA = 0x08;        // Falling edge trigger for INT1
EIMSK = 0x02;        // Enable INT1
```

**Operation**:
- `judge = 1`: Traffic light running
- `judge = 0`: All LEDs off (stopped)

**ISR Handler**:
```c
ISR(INT1_vect) {
    judge = !judge;   // Toggle system on/off
}
```

---

## Setup and Running

### Hardware Requirements
- Arduino Uno (ATmega328P)
- LEDs (8 for PORTB, 8 for PORTC)
- Push buttons (for external interrupts)
- Breadboard and connecting wires

### External Interrupt Pins
- INT0: PD2
- INT1: PD3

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

1. **Interrupt Basics**: ISR (Interrupt Service Routine) concept
2. **Global Interrupt Enable**: `sei()` and `cli()` functions
3. **Timer Interrupts**: Compare match and overflow interrupts
4. **External Interrupts**: INT0 and INT1 with edge triggering
5. **Interrupt Vectors**: Table of interrupt handlers
6. **volatile Keyword**: Declaring variables shared between ISR and main

## Interrupt Vector Table (ATmega328P)

| Vector | Source | Description |
|--------|--------|-------------|
| INT0_vect | External Interrupt 0 | Pin PD2 |
| INT1_vect | External Interrupt 1 | Pin PD3 |
| TIMER0_COMPA_vect | Timer0 Compare Match A | |
| TIMER0_OVF_vect | Timer0 Overflow | |
| TIMER1_COMPA_vect | Timer1 Compare Match A | |
| TIMER1_OVF_vect | Timer1 Overflow | |
| USART_RX_vect | USART RX Complete | |

## Timing Calculations

### Timer1 (16 MHz, 1:256 prescaler)
```
OCR1A = 6250
Time per interrupt = 6250 × 256 / 16,000,000 = 0.1 seconds
Full cycle = 160 × 0.1 = 16 seconds
```

---

## References

- ATmega328P Datasheet (Interrupts section)
- AVR GCC Documentation (avr/interrupt.h)
- Atmel Studio 7
