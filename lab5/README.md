# EIE3373 Lab 5 - ARM Cortex-M3 Programming (STM32)

## Overview

Lab 5 transitions from 8-bit AVR to 32-bit ARM Cortex-M3 programming using the STM32F103RB microcontroller. Students learn STM32 hardware abstraction layer (HAL) and standard peripheral library programming, including GPIO, timers, interrupts, and USART communication.

## Target Hardware

- **Microcontroller**: STM32F103RB (ARM Cortex-M3)
- **Clock Frequency**: 72 MHz
- **Development Board**: STM32 Nucleo-64 or compatible

## Subprojects

### Lab5A - Basic GPIO Output

**Purpose**: Turn on the on-board LED

**Functionality**:
- Enables APB2 peripheral clock for GPIOA
- Configures PA5 as output (push-pull, 2MHz)
- Sets PA5 high to turn on LED

**GPIO Configuration** (Register-level):
```c
RCC->APB2ENR |= RCC_APB2Periph_GPIOA;  // Enable clock
GPIOA->CRL &= ~0x00F00000;             // Clear config
GPIOA->CRL |= 0 << 22 | 2 << 20;        // Output PP, 2MHz
GPIOA->BSRR |= 0x20;                    // Set PA5 high
```

---

### Lab5B - LED Blinking

**Purpose**: Blink the on-board LED using software delay

**Functionality**:
- Configures PA5 as output
- Toggles LED on and off with delay loops
- Demonstrates basic LED control

**Note**: Contains two implementations - one with register-level code and one using STM32 HAL library functions.

**HAL Implementation**:
```c
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

GPIO_InitTypeDef OnboardLED;
OnboardLED.GPIO_Pin = GPIO_Pin_5;
OnboardLED.GPIO_Speed = GPIO_Speed_2MHz;
OnboardLED.GPIO_Mode = GPIO_Mode_Out_PP;
GPIO_Init(GPIOA, &OnboardLED);

GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);
```

---

### Lab5C - SysTick Timer

**Purpose**: LED blinking using SysTick timer for precise delays

**Functionality**:
- Configures SysTick for 1ms interrupts
- Implements millisecond delay function
- Toggles LED every 500ms

**SysTick Configuration**:
```c
SystemCoreClockUpdate();
SysTick_Config(SystemCoreClock / 1000);  // 1ms tick

void SysTick_Handler() {
    if (msTicks != 0)
        msTicks--;
}

void DelayMs(uint32_t ms) {
    msTicks = ms;
    while (msTicks);
}
```

---

### Lab5D - Button Input

**Purpose**: Read on-board button and control LED

**Functionality**:
- Configures PA5 as output (LED)
- Configures PC13 as input (button)
- Reads button state and controls LED
- Active-low button (pressed = 0)

**GPIO Configuration**:
```c
// LED (PA5)
GPIO_InitTypeDef OnboardLED;
OnboardLED.GPIO_Pin = GPIO_Pin_5;
OnboardLED.GPIO_Mode = GPIO_Mode_Out_PP;

// Button (PC13)
GPIO_InitTypeDef OnboardButton;
OnboardButton.GPIO_Pin = GPIO_Pin_13;
OnboardButton.GPIO_Mode = GPIO_Mode_IN_FLOATING;
```

---

### Lab5E - Toggle Button

**Purpose**: Button press toggles LED on/off

**Functionality**:
- Uses button state variable
- Debounce delay prevents multiple toggles
- Toggles LED on each button press

**Logic**:
```c
if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == 0) {
    state = state ^ 1;
    for(int i=0; i<2500000; i++);  // Debounce
}
if (state == 0)
    GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET);
else
    GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);
```

---

### Lab5F - Timer Interrupt Traffic Light

**Purpose**: Traffic light system using Timer2 interrupt

**Functionality**:
- Configures Timer2 for 100ms interrupts
- Uses macros for LED pin definitions
- Implements traffic light state machine
- Green LED flashing in interrupt during pedestrian phase

**Timer Configuration**:
```c
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

TIM_TimeBaseInitTypeDef TIM2_Init;
TIM2_Init.TIM_Prescaler = 18000-1;   // 72MHz/18000 = 4kHz
TIM2_Init.TIM_Period = 400-1;         // 4kHz/400 = 10Hz (100ms)
TIM2_Init.TIM_CounterMode = TIM_CounterMode_Up;

TIM_TimeBaseInit(TIM2, &TIM2_Init);
TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
NVIC_EnableIRQ(TIM2_IRQn);
```

**LED Pin Mappings**:
| Light | Pin |
|-------|-----|
| Light3 Red | PA5 |
| Light3 Yellow | PA6 |
| Light3 Green | PA7 |
| Light2 Red | PA9 |
| Light2 Yellow | PA8 |
| Light2 Green | PB10 |
| Light1 Red | PB5 |
| Light1 Green | PB3 |

---

### Lab5G - External Counter

**Purpose**: Counter using external clock on Timer2

**Functionality**:
- Configures Timer2 for external clock input (TI2)
- Counts external pulses on PA1
- Toggles PB8 on each timer overflow

**Configuration**:
```c
TIM_TIxExternalClockConfig(TIM2, TIM_TIxExternalCLK1Source_TI2,
                           TIM_ICPolarity_Rising, 0);
```

---

### Lab5H - Timer + External Interrupt

**Purpose**: Traffic light with external interrupt control

**Functionality**:
- Timer2 for traffic light timing
- External interrupt (EXTI1) on PA1 for on/off control
- Mode toggle via button press

**External Interrupt Configuration**:
```c
GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource1);

EXTI_InitTypeDef EXTI_init;
EXTI_init.EXTI_Line = EXTI_Line1;
EXTI_init.EXTI_Mode = EXTI_Mode_Interrupt;
EXTI_init.EXTI_Trigger = EXTI_Trigger_Falling;
EXTI_init.EXTI_LineCmd = ENABLE;
EXTI_Init(&EXTI_init);
```

---

### Lab5I - USART Communication

**Purpose**: Serial communication with interrupt handling

**Functionality**:
- Configures USART2 (PA2=TX, PA3=RX)
- 9600 baud, 8N1
- Uses RXNE and TC interrupts
- Echoes received character 10 times

**USART Configuration**:
```c
RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

USART_InitTypeDef USART_InitStructure;
USART_InitStructure.USART_BaudRate = 9600;
USART_InitStructure.USART_WordLength = USART_WordLength_8b;
USART_InitStructure.USART_StopBits = USART_StopBits_1;
USART_InitStructure.USART_Parity = USART_Parity_No;
USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
USART_Init(USART2, &USART_InitStructure);

USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
USART_ITConfig(USART2, USART_IT_TC, ENABLE);
```

---

## Setup and Running

### Hardware Requirements
- STM32 Nucleo-64 board (STM32F103RB)
- USB cable (for programming and debug)
- PC with terminal software

### Software Requirements
- Keil uVision 5
- STM32 Standard Peripheral Library or HAL
- ST-LINK driver

### Programming Steps
1. Open project in Keil uVision
2. Build project (F7)
3. Connect board via ST-LINK
4. Download to flash (F8)
5. Use serial terminal to interact

---

## Key Concepts Learned

1. **ARM Cortex-M3 Architecture**: 32-bit processor, NVIC, SysTick
2. **STM32 HAL vs Register-level**: Two programming approaches
3. **GPIO Configuration**: Push-pull, open-drain, speed settings
4. **Timer Programming**: Prescaler, period, interrupt configuration
5. **External Interrupts**: EXTI configuration, NVIC
6. **USART Communication**: STM32 serial programming
7. **Clock System**: APB1, APB2, SysTick configuration

## Important Differences from AVR

| Feature | AVR (8-bit) | STM32 (32-bit) |
|---------|-------------|----------------|
| Clock | 16 MHz | 72 MHz |
| Data Width | 8-bit | 32-bit |
| Registers | Simple | Complex (RCC, GPIO, etc.) |
| Timer | 8/16-bit | 16-bit with many features |
| Interrupt | Simple vector | NVIC with priorities |
| Programming | Atmel Studio | Keil/IAR |

## Clock Configuration

- **SysTick**: 72 MHz / 18000 = 4 kHz -> Period 400 = 100ms
- **APB1**: Max 36 MHz (timers 2-7)
- **APB2**: Max 72 MHz (GPIO, USART1)

## References

- STM32F103RB Datasheet
- STM32F10x Standard Peripheral Library
- Keil uVision 5 Documentation
- STM32 Nucleo-64 User Manual
