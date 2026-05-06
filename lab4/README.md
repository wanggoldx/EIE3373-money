# EIE3373 Lab 4 - Serial Communication Programming

## Overview

Lab 4 introduces AVR USART (Universal Synchronous/Asynchronous Receiver/Transmitter) serial communication. Students learn both polling-based and interrupt-driven serial communication with a PC terminal.

## Target Hardware

- **Microcontroller**: ATmega328P (Arduino Uno)
- **Clock Frequency**: 16 MHz
- **Serial Interface**: USART0 (UART)

## Subprojects

### Lab4A - Basic Serial Communication (Polling)

**Purpose**: Echo received characters back to PC

**Functionality**:
- Configures USART0 for 8N1 (8 data bits, no parity, 1 stop bit)
- Polls for received data using RXC0 flag
- Echoes received character back to terminal
- Uses polling method (waits for flags)

**USART Configuration** (4800 baud):
```c
UCSR0B = (1<<TXEN0) | (1<<RXEN0);  // Enable TX and RX
UCSR0C = (1<<UCSZ01) | (1<<UCSZ00); // 8 data bits
UBRR0 = 0xCF;                        // 4800 baud @ 16MHz
```

**Functions**:
```c
unsigned char receive() {
    while(!(UCSR0A & (1<<RXC0)));  // Wait for RX complete
    return UDR0;
}

void send(unsigned char s) {
    while(!(UCSR0A & (1<<UDRE0))); // Wait for TX buffer empty
    UDR0 = s;
}
```

---

### Lab4B - Serial Protocol

**Purpose**: Simple protocol - responds to "Hi" with "Bye!"

**Functionality**:
- Sends "We Are Ready!" on startup
- Listens for "H" then "i" sequence
- Responds with "Bye!" when sequence matched
- Uses state machine for protocol handling

**Protocol**:
1. Initial message: "We Are Ready! "
2. Receive 'H' (sets state=1)
3. Receive 'i' (if state=1, send "Bye!" and reset)
4. Any other character resets state

**USART Configuration** (9600 baud):
```c
UBRR0 = 0x67;  // 9600 baud @ 16MHz
```

---

### Lab4C - Serial Echo with Flow Control

**Purpose**: Echo received character 10 times, wait for confirmation

**Functionality**:
- Continuously sends 'a' when no data received
- On character received: echo it 10 times
- Wait for same character to be sent back to confirm
- Demonstrates basic flow control

**Logic**:
```c
if (!(UCSR0A & (1<<RXC0))) {
    send('a');                          // Send 'a' when idle
} else {
    input = UDR0;
    for(int i=0; i<10; i++)
        send(input);                    // Echo 10 times
    while(receive() != input);         // Wait for confirmation
}
```

---

### Lab4D1 - Interrupt-Driven Serial Communication

**Purpose**: USART communication using interrupts

**Functionality**:
- Uses USART_RX_vect for receive interrupt
- Uses USART_UDRE_vect for transmit interrupt
- Non-blocking communication
- Responds to "Hi" with "Bye!" using interrupts

**Interrupt Configuration**:
```c
UCSR0B = (1<<TXEN0) | (1<<RXEN0) |
         (1<<RXCIE0) | (1<<UDRIE0);  // Enable TX, RX, and interrupts
```

**ISR Handlers**:
```c
ISR(USART_RX_vect) {
    // Handle received character
}

ISR(USART_UDRE_vect) {
    // Handle transmit buffer empty
}
```

**Mode States**:
- mode=0: Initial state, sending "We Are Ready!"
- mode=1: Waiting for "Hi" sequence
- mode=2: Sending "Bye!"

---

### Lab4D2 - Interrupt-Driven Echo

**Purpose**: Interrupt-based echo with confirmation

**Functionality**:
- Uses USART_RX_vect for receiving
- Uses USART_UDRE_vect for transmitting
- Sends 'a' continuously when idle
- On receive: echo character 10 times
- Wait for confirmation character to reset

**Mode States**:
- mode=0: Idle, sending 'a'
- mode=1: Received character, sending 10 echoes
- mode=2: Waiting for confirmation

---

## Setup and Running

### Hardware Requirements
- Arduino Uno (ATmega328P)
- USB cable for serial communication
- PC with terminal software (PuTTY, TeraTerm, Arduino Serial Monitor)

### Serial Connection
- TX: Pin 1 (PD1)
- RX: Pin 0 (PD0)

### Software Requirements
- Atmel Studio 7 or AVR-GCC toolchain
- Terminal software (9600-4800 baud, 8N1)

### Terminal Settings
- Baud Rate: 9600 (Lab4B-D), 4800 (Lab4A)
- Data Bits: 8
- Parity: None
- Stop Bits: 1
- Flow Control: None

---

## Key Concepts Learned

1. **USART Basics**: Universal Synchronous/Asynchronous Receiver/Transmitter
2. **Baud Rate Calculation**: UBRR = F_CPU/(16*BAUD) - 1
3. **Polling vs Interrupts**: Two approaches for serial communication
4. **USART Registers**:
   - UDR0: Data Register
   - UCSR0A: Control Status Register A
   - UCSR0B: Control Status Register B
   - UCSR0C: Control Status Register C
   - UBRR0: Baud Rate Register
5. **Protocol Design**: Simple state machine for message handling
6. **Flow Control**: Basic confirmation mechanism

## Baud Rate Calculations (16 MHz)

| Desired Baud | UBRR Value | Actual Baud | Error |
|-------------|------------|-------------|-------|
| 2400 | 416 | 2404 | 0.16% |
| 4800 | 207 | 4808 | 0.16% |
| 9600 | 103 | 9615 | 0.16% |
| 14400 | 68 | 14423 | 0.16% |
| 19200 | 51 | 19230 | 0.16% |

Formula: `UBRR = F_CPU / (16 * BAUD) - 1`

## USART Registers

| Register | Description |
|----------|-------------|
| UDR0 | USART Data Register (read/write) |
| UCSR0A | USART Control and Status Register A |
| UCSR0B | USART Control and Status Register B |
| UCSR0C | USART Control and Status Register C |
| UBRR0H | USART Baud Rate Register High |
| UBRR0L | USART Baud Rate Register Low |

## References

- ATmega328P Datasheet (USART section)
- AVR GCC Documentation
- Atmel Studio 7
