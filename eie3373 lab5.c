//lab5a
#include "stm32f10x.h"

int main(void)
{
	//GPIO set up for PA5 (on-board LED)
	RCC->APB2ENR |= RCC_APB2Periph_GPIOA; //PA5, Enable APB2 peripheral clock
	GPIOA->CRL &= ~0x00F00000; //clear the setting
	GPIOA->CRL |= 0 << 22 | 2 << 20; //GPIO_Mode_Out_PP, GPIO_Speed_2MHz
	GPIOA->BSRR |= 0x20;
	while(1)
	{	
	}
}

//lab5b
#include "stm32f10x.h" // Device header
void delay(int t) {
	int i;
	for(i = 0; i < t; i++) GPIOA->BSRR |= 0x01; // do something to PA0
}

int main(void) 
{
	RCC->APB2ENR |= RCC_APB2Periph_GPIOA; //PA5, enable APB2 peripheral clock
	GPIOA->CRL &= ~0x00F00000; //clear the setting
	GPIOA->CRL |= 0 << 22 | 2 << 20; //GPIO_Mode_Out_PP, GPIO_Speed_2MHz
	while(1) {
		GPIOA->BSRR |= 0x20;
		delay(4000000);
		GPIOA->BRR |= 0x20;
		delay(500000);
	}
}

int main(){
	//setup
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef OnboardLED;
	OnboardLED.GPIO_Pin = GPIO_Pin_5;
	OnboardLED.GPIO_Speed = GPIO_Speed_2MHz;
	OnboardLED.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &OnboardLED);

	while(1){
	//program run here
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);
		delay(4000000);
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET);
		delay(4000000);
	}
}


//lab5c
#include "stm32f10x.h" // Device header
static __IO uint32_t msTicks;
void DelayMs(uint32_t ms)
{
	msTicks = ms; // Reload us value
	while (msTicks); // Wait until msTicks reaches zero
}
// SysTick_Handler function will be called every 1 ms
void SysTick_Handler()
{
	if (msTicks != 0)
	msTicks--;
}
int main(void) {
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); // Enable APB2
	GPIO_InitTypeDef OnboardLED;
	OnboardLED.GPIO_Pin = GPIO_Pin_5;
	OnboardLED.GPIO_Speed = GPIO_Speed_2MHz;
	OnboardLED.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &OnboardLED);
	SystemCoreClockUpdate(); // Update SystemCoreClock value
	SysTick_Config(SystemCoreClock / 1000);	//Ticks per 1 ms
	// Configure the SysTick timer to overflow every 1 ms
	
	while(1) {
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET);
		DelayMs(500);
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET);
		DelayMs(500);
	}
}

//lab5d
#include "stm32f10x.h" // Device header
int main(void) {
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); // Enable GPIOA
	
	GPIO_InitTypeDef OnboardLED; //onboardLED setting
	OnboardLED.GPIO_Pin = GPIO_Pin_5;
	OnboardLED.GPIO_Speed = GPIO_Speed_2MHz;
	OnboardLED.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &OnboardLED);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE); // Enable GPIOC
	
	GPIO_InitTypeDef OnboardButton;
	OnboardButton.GPIO_Pin = GPIO_Pin_13;
	OnboardButton.GPIO_Mode = GPIO_Mode_IN_FLOATING;//GPIO_Mode_IPU;
	OnboardButton.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(GPIOC, &OnboardButton);
	
	while(1)
	{
	if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == 0)
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET); //light on
	else
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET); //light off
	}
}

//lab5e
#include "stm32f10x.h" // Device header
int main(void) {
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); // Enable GPIOA
	
	GPIO_InitTypeDef OnboardLED; //onboardLED setting
	OnboardLED.GPIO_Pin = GPIO_Pin_5;
	OnboardLED.GPIO_Speed = GPIO_Speed_2MHz;
	OnboardLED.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &OnboardLED);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE); // Enable GPIOC
	
	GPIO_InitTypeDef OnboardButton;
	OnboardButton.GPIO_Pin = GPIO_Pin_13;
	OnboardButton.GPIO_Mode = GPIO_Mode_IN_FLOATING;//GPIO_Mode_IPU;//GPIO_Mode_IPD;
	OnboardButton.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(GPIOC, &OnboardButton);
	
	int state=0;
	
	while(1)
	{
		
	if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == 0)//button push
	{
		state = state^1;
		for(int i=0;i<2500000;i++);
	}
	
	if (state==0)
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_RESET); //light off
	else
		GPIO_WriteBit(GPIOA, GPIO_Pin_5, Bit_SET); //light on
	}
}

//lab5f
#include "stm32f10x.h"                  // Device header

#define Light3_R GPIOA,GPIO_Pin_5
#define Light3_Y GPIOA,GPIO_Pin_6
#define Light3_G GPIOA,GPIO_Pin_7

#define Light2_R GPIOA,GPIO_Pin_9
#define Light2_Y GPIOA,GPIO_Pin_8
#define Light2_G GPIOB,GPIO_Pin_10

#define Light1_R GPIOB,GPIO_Pin_5
#define Light1_G GPIOB,GPIO_Pin_3
	
int time = 0;
int state = 0;

void TIM2_IRQHandler(void){
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET){
		
		if(time == 160){	time = 0; }
		else{	time++; }
		
		if(130<=time && time<140){
			if(state == 1) { state = 0; }
			else{ state = 1; }
			GPIO_WriteBit(Light1_G,state);
		}
		
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}

int main(){
	//setup
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef LED_Init;
	LED_Init.GPIO_Pin = GPIO_Pin_All;
	LED_Init.GPIO_Speed = GPIO_Speed_2MHz;
	LED_Init.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &LED_Init);
	GPIO_Init(GPIOB, &LED_Init);
	//defind the GPIO pin
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	TIM_TimeBaseInitTypeDef TIM2_Init;
	TIM2_Init.TIM_Prescaler	= 18000-1; // 72Mhz*0.25ms = 18000
	TIM2_Init.TIM_Period = 400-1;	// 100ms/0.25ms = 400, 0.1s
	TIM2_Init.TIM_CounterMode = TIM_CounterMode_Up;//interrupt is counter up
	TIM2_Init.TIM_ClockDivision = 0;//PWM use this 
	TIM2_Init.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM2_Init);
	TIM_Cmd(TIM2, ENABLE);
	//defind the Timer 2

	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);	//Enable update Timer 2
	NVIC_EnableIRQ(TIM2_IRQn);
	
	while(1){
		//run here
		if(0<=time && time<50){
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light1_G,0);
		
			GPIO_WriteBit(Light2_R,0);			
			GPIO_WriteBit(Light2_Y,0);
			GPIO_WriteBit(Light2_G,1);
						
			GPIO_WriteBit(Light3_R,1);
			GPIO_WriteBit(Light3_Y,0);
			GPIO_WriteBit(Light3_G,0);
		}
		
		if(50<=time && time<60){
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light1_G,0);
		
			GPIO_WriteBit(Light2_R,0);			
			GPIO_WriteBit(Light2_Y,1);
			GPIO_WriteBit(Light2_G,0);
						
			GPIO_WriteBit(Light3_R,1);
			GPIO_WriteBit(Light3_Y,0);
			GPIO_WriteBit(Light3_G,0);
		}
		
		if(60<=time && time<70){
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light1_G,0);
		
			GPIO_WriteBit(Light2_R,1);			
			GPIO_WriteBit(Light2_Y,0);
			GPIO_WriteBit(Light2_G,0);
						
			GPIO_WriteBit(Light3_R,1);
			GPIO_WriteBit(Light3_Y,0);
			GPIO_WriteBit(Light3_G,0);
		}
		
		if(70<=time && time<80){
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light1_G,0);
		
			GPIO_WriteBit(Light2_R,1);			
			GPIO_WriteBit(Light2_Y,0);
			GPIO_WriteBit(Light2_G,0);
						
			GPIO_WriteBit(Light3_R,1);
			GPIO_WriteBit(Light3_Y,1);
			GPIO_WriteBit(Light3_G,0);
		}
		
		if(80<=time && time<130){
			GPIO_WriteBit(Light1_R,0);
			GPIO_WriteBit(Light1_G,1);
		
			GPIO_WriteBit(Light2_R,1);			
			GPIO_WriteBit(Light2_Y,0);
			GPIO_WriteBit(Light2_G,0);
						
			GPIO_WriteBit(Light3_R,0);
			GPIO_WriteBit(Light3_Y,0);
			GPIO_WriteBit(Light3_G,1);
		}
		
		if(130<=time && time<140){
			GPIO_WriteBit(Light1_R,0);
			//light1 green in interrupt
		
			GPIO_WriteBit(Light2_R,1);			
			GPIO_WriteBit(Light2_Y,0);
			GPIO_WriteBit(Light2_G,0);
						
			GPIO_WriteBit(Light3_R,0);
			GPIO_WriteBit(Light3_Y,1);
			GPIO_WriteBit(Light3_G,0);
		}
		
		if(140<=time && time<150){
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light1_G,0);
		
			GPIO_WriteBit(Light2_R,1);			
			GPIO_WriteBit(Light2_Y,0);
			GPIO_WriteBit(Light2_G,0);
						
			GPIO_WriteBit(Light3_R,1);
			GPIO_WriteBit(Light3_Y,0);
			GPIO_WriteBit(Light3_G,0);
		}
		
		if(150<=time && time<160){
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light1_G,0);
		
			GPIO_WriteBit(Light2_R,1);			
			GPIO_WriteBit(Light2_Y,1);
			GPIO_WriteBit(Light2_G,0);
						
			GPIO_WriteBit(Light3_R,1);
			GPIO_WriteBit(Light3_Y,0);
			GPIO_WriteBit(Light3_G,0);
		}
	}
}

/*
#include "stm32f10x.h"                  // Device header

#define Light3_R GPIOA,GPIO_Pin_5
#define Light3_Y GPIOA,GPIO_Pin_6
#define Light3_G GPIOA,GPIO_Pin_7

#define Light2_R GPIOB,GPIO_Pin_6
#define Light2_Y GPIOA,GPIO_Pin_9
#define Light2_G GPIOA,GPIO_Pin_8

#define Light1_R GPIOB,GPIO_Pin_5
#define Light1_G GPIOA,GPIO_Pin_10

	
int time = 0;
int state = 0;

void ClearAllLED(){
	
	GPIO_WriteBit(Light3_R,Bit_RESET);
	GPIO_WriteBit(Light3_Y,Bit_RESET);
	GPIO_WriteBit(Light3_G,Bit_RESET);
	GPIO_WriteBit(Light2_R,Bit_RESET);
	GPIO_WriteBit(Light2_Y,Bit_RESET);
	GPIO_WriteBit(Light2_G,Bit_RESET);
	GPIO_WriteBit(Light1_R,Bit_RESET);
	GPIO_WriteBit(Light1_G,Bit_RESET);
	
}

void TIM2_IRQHandler(void){
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET){
		
		if(time == 160){	time = 0; }
		else{	time++; }
		
		if(130<=time && time<140){
			if(state == 1) { state = 0; }
			else{ state = 1; }
			GPIO_WriteBit(Light1_G,state);
		}
		
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}

int main(){
	//setup
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef LED_Init;
	LED_Init.GPIO_Pin = GPIO_Pin_All;
	LED_Init.GPIO_Speed = GPIO_Speed_2MHz;
	LED_Init.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &LED_Init);
	GPIO_Init(GPIOB, &LED_Init);
	//defind the GPIO pin
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	TIM_TimeBaseInitTypeDef TIM2_Init;
	TIM2_Init.TIM_Prescaler	= 18000-1; // 72Mhz*0.25ms = 18000
	TIM2_Init.TIM_Period = 400-1;	// 100ms/0.25ms = 400
	TIM2_Init.TIM_CounterMode = TIM_CounterMode_Up;
	TIM2_Init.TIM_ClockDivision = 0;
	TIM2_Init.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM2_Init);
	TIM_Cmd(TIM2, ENABLE);
	//defind the Timer 2

	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);	//Enable update Timer 2
	NVIC_EnableIRQ(TIM2_IRQn);
	
	while(1){
		//run here
		if(0<=time && time<50){
			GPIO_WriteBit(Light2_R,0);
			GPIO_WriteBit(Light2_Y,0);
			
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light2_G,1);
			GPIO_WriteBit(Light3_R,1);
		}
		
		if(50<=time && time<60){
			GPIO_WriteBit(Light2_G,0);
			
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light2_Y,1);
			GPIO_WriteBit(Light3_R,1);
		}
		
		if(60<=time && time<70){
			GPIO_WriteBit(Light2_Y,0);
			
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light2_R,1);
			GPIO_WriteBit(Light3_R,1);
		}
		
		if(70<=time && time<80){
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light2_R,1);
			GPIO_WriteBit(Light3_R,1);
			GPIO_WriteBit(Light3_Y,1);
		}
		
		if(80<=time && time<130){
			GPIO_WriteBit(Light1_R,0);
			GPIO_WriteBit(Light3_R,0);
			GPIO_WriteBit(Light3_Y,0);
			
			GPIO_WriteBit(Light1_G,1);
			GPIO_WriteBit(Light2_R,1);
			GPIO_WriteBit(Light3_G,1);
		}
		
		if(130<=time && time<140){
			GPIO_WriteBit(Light3_G,0);
			
			//Light1_G is blinking
			GPIO_WriteBit(Light2_R,1);
			GPIO_WriteBit(Light3_Y,1);
		}
		
		if(140<=time && time<150){
			GPIO_WriteBit(Light1_G,0);
			GPIO_WriteBit(Light3_Y,0);
			
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light2_R,1);
			GPIO_WriteBit(Light3_R,1);
		}
		
		if(150<=time && time<160){
			GPIO_WriteBit(Light1_R,1);
			GPIO_WriteBit(Light2_R,1);
			GPIO_WriteBit(Light2_Y,1);
			GPIO_WriteBit(Light3_R,1);
		}
	}
}
*/

//lab5G
#include "stm32f10x.h"                  // Device header

int state=0;

int main(){
	//setup
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef LED_Init;
	LED_Init.GPIO_Pin = GPIO_Pin_8;
	LED_Init.GPIO_Speed = GPIO_Speed_2MHz;
	LED_Init.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &LED_Init);
	//defind the GPIO pin
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	TIM_TimeBaseInitTypeDef TIM2_Init;
	TIM2_Init.TIM_Prescaler	= 0;
	TIM2_Init.TIM_Period = 3-1;
	TIM2_Init.TIM_CounterMode = TIM_CounterMode_Up;
	TIM2_Init.TIM_ClockDivision = 0;
	TIM2_Init.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM2_Init);
	TIM_Cmd(TIM2, ENABLE);
	//defind the Timer 2
	
	TIM_TIxExternalClockConfig(TIM2, TIM_TIxExternalCLK1Source_TI2, TIM_ICPolarity_Rising, 0);	//
	
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);	//Enable update Timer 2
	NVIC_EnableIRQ(TIM2_IRQn);	//Enable Interrupt
	
	while(1){}
}

void TIM2_IRQHandler(void){
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET){
		
		if(state == 0){
			GPIO_WriteBit(GPIOB, GPIO_Pin_8, RESET);
			state = 1;
		}else{
			GPIO_WriteBit(GPIOB, GPIO_Pin_8, SET);
			state = 0;
		}

		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
	TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
}

//lab5H
#include "stm32f10x.h"                  // Device header

#define Light3_R GPIOA,GPIO_Pin_5
#define Light3_Y GPIOA,GPIO_Pin_6
#define Light3_G GPIOA,GPIO_Pin_7

#define Light2_R GPIOA,GPIO_Pin_9
#define Light2_Y GPIOA,GPIO_Pin_8
#define Light2_G GPIOB,GPIO_Pin_10

#define Light1_R GPIOB,GPIO_Pin_5
#define Light1_G GPIOB,GPIO_Pin_3
	
int time = 0;
int state = 0;
int mode=1;

void ClearAllLED(){
	
	GPIO_WriteBit(Light3_R,Bit_RESET);
	GPIO_WriteBit(Light3_Y,Bit_RESET);
	GPIO_WriteBit(Light3_G,Bit_RESET);
	GPIO_WriteBit(Light2_R,Bit_RESET);
	GPIO_WriteBit(Light2_Y,Bit_RESET);
	GPIO_WriteBit(Light2_G,Bit_RESET);
	GPIO_WriteBit(Light1_R,Bit_RESET);
	GPIO_WriteBit(Light1_G,Bit_RESET);
	
}

void TIM2_IRQHandler(void){
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET){
		
		if(time == 160){	time = 0; }
		else{	time++; }
		
		if(130<=time && time<140){
			if(state == 1) { state = 0; }
			else{ state = 1; }
			GPIO_WriteBit(Light1_G,state);
		}
		
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}


void EXTI1_IRQHandler(void){

		if(mode == 1) { mode = 0; }
		else{ mode = 1; }
		
		EXTI_ClearITPendingBit(EXTI_Line1);
}

int main(){
	//setup
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef LED_Init;
	LED_Init.GPIO_Pin = GPIO_Pin_All;
	LED_Init.GPIO_Speed = GPIO_Speed_2MHz;
	LED_Init.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &LED_Init);
	GPIO_Init(GPIOB, &LED_Init);
	//defind the GPIO pin
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	TIM_TimeBaseInitTypeDef TIM2_Init;
	TIM2_Init.TIM_Prescaler	= 18000-1; // 72Mhz*0.25ms = 18000
	TIM2_Init.TIM_Period = 400-1;	// 100ms/0.25ms = 400, 0.1s
	TIM2_Init.TIM_CounterMode = TIM_CounterMode_Up;//interrupt is counter up
	TIM2_Init.TIM_ClockDivision = 0;//PWM use this 
	TIM2_Init.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM2_Init);
	TIM_Cmd(TIM2, ENABLE);
	//defind the Timer 2

	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);	//Enable update Timer 2
	NVIC_EnableIRQ(TIM2_IRQn);
	
	GPIO_InitTypeDef PA1_Init;
	PA1_Init.GPIO_Pin = GPIO_Pin_1;
	PA1_Init.GPIO_Mode = GPIO_Mode_IPU;
	PA1_Init.GPIO_Speed = GPIO_Speed_10MHz;
	GPIO_Init(GPIOA, &PA1_Init);
	//defind PA1 as input
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource1);
	EXTI_InitTypeDef EXTI_init;
	EXTI_init.EXTI_Line = EXTI_Line1;
	EXTI_init.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_init.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_init.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_init);
	//defind EXTI config for PA1
	
	NVIC_InitTypeDef NVIC_init;
	NVIC_init.NVIC_IRQChannelCmd = ENABLE;
	NVIC_init.NVIC_IRQChannel = EXTI1_IRQn;
	NVIC_init.NVIC_IRQChannelPreemptionPriority = 0x00;
	NVIC_Init(&NVIC_init);
	//enable interrupt
	
	while(1){
		//run here
		if (mode==1)
		{
			if(0<=time && time<50){
				GPIO_WriteBit(Light1_R,1);
				GPIO_WriteBit(Light1_G,0);
			
				GPIO_WriteBit(Light2_R,0);			
				GPIO_WriteBit(Light2_Y,0);
				GPIO_WriteBit(Light2_G,1);
							
				GPIO_WriteBit(Light3_R,1);
				GPIO_WriteBit(Light3_Y,0);
				GPIO_WriteBit(Light3_G,0);
			}
			
			if(50<=time && time<60){
				GPIO_WriteBit(Light1_R,1);
				GPIO_WriteBit(Light1_G,0);
			
				GPIO_WriteBit(Light2_R,0);			
				GPIO_WriteBit(Light2_Y,1);
				GPIO_WriteBit(Light2_G,0);
							
				GPIO_WriteBit(Light3_R,1);
				GPIO_WriteBit(Light3_Y,0);
				GPIO_WriteBit(Light3_G,0);
			}
			
			if(60<=time && time<70){
				GPIO_WriteBit(Light1_R,1);
				GPIO_WriteBit(Light1_G,0);
			
				GPIO_WriteBit(Light2_R,1);			
				GPIO_WriteBit(Light2_Y,0);
				GPIO_WriteBit(Light2_G,0);
							
				GPIO_WriteBit(Light3_R,1);
				GPIO_WriteBit(Light3_Y,0);
				GPIO_WriteBit(Light3_G,0);
			}
			
			if(70<=time && time<80){
				GPIO_WriteBit(Light1_R,1);
				GPIO_WriteBit(Light1_G,0);
			
				GPIO_WriteBit(Light2_R,1);			
				GPIO_WriteBit(Light2_Y,0);
				GPIO_WriteBit(Light2_G,0);
							
				GPIO_WriteBit(Light3_R,1);
				GPIO_WriteBit(Light3_Y,1);
				GPIO_WriteBit(Light3_G,0);
			}
			
			if(80<=time && time<130){
				GPIO_WriteBit(Light1_R,0);
				GPIO_WriteBit(Light1_G,1);
			
				GPIO_WriteBit(Light2_R,1);			
				GPIO_WriteBit(Light2_Y,0);
				GPIO_WriteBit(Light2_G,0);
							
				GPIO_WriteBit(Light3_R,0);
				GPIO_WriteBit(Light3_Y,0);
				GPIO_WriteBit(Light3_G,1);
			}
			
			if(130<=time && time<140){
				GPIO_WriteBit(Light1_R,0);
				//light1 green in interrupt
			
				GPIO_WriteBit(Light2_R,1);			
				GPIO_WriteBit(Light2_Y,0);
				GPIO_WriteBit(Light2_G,0);
							
				GPIO_WriteBit(Light3_R,0);
				GPIO_WriteBit(Light3_Y,1);
				GPIO_WriteBit(Light3_G,0);
			}
			
			if(140<=time && time<150){
				GPIO_WriteBit(Light1_R,1);
				GPIO_WriteBit(Light1_G,0);
			
				GPIO_WriteBit(Light2_R,1);			
				GPIO_WriteBit(Light2_Y,0);
				GPIO_WriteBit(Light2_G,0);
							
				GPIO_WriteBit(Light3_R,1);
				GPIO_WriteBit(Light3_Y,0);
				GPIO_WriteBit(Light3_G,0);
			}
			
			if(150<=time && time<160){
				GPIO_WriteBit(Light1_R,1);
				GPIO_WriteBit(Light1_G,0);
			
				GPIO_WriteBit(Light2_R,1);			
				GPIO_WriteBit(Light2_Y,1);
				GPIO_WriteBit(Light2_G,0);
							
				GPIO_WriteBit(Light3_R,1);
				GPIO_WriteBit(Light3_Y,0);
				GPIO_WriteBit(Light3_G,0);
			}
		}
		else
			ClearAllLED();
	}
}

//lab5I
#include "stm32f10x.h"                  // Device header
#include "string.h"

unsigned char flag;
int mode=0;
int time=0;

int main(){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	//Enable A2 as Tx

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure); 
	//Enable A3 as Rx
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 9600;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	
	USART_Init(USART2, &USART_InitStructure);
	USART_Cmd(USART2, ENABLE);
	
	
	NVIC_InitTypeDef NVIC_InitStructure;
	USART_ITConfig(USART2,USART_IT_RXNE,ENABLE);
	NVIC_InitStructure.NVIC_IRQChannel=USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x00;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	USART_ITConfig(USART2,USART_IT_TC,ENABLE);
	NVIC_InitStructure.NVIC_IRQChannel=USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x00;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	//enable interrputer
		
	while(1){}
}

void USART2_IRQHandler() {
	if(USART_GetITStatus(USART2, USART_IT_TC) != RESET) {
		if(mode == 0){ USART_SendData(USART2, 'a'); }
		
		if(mode == 1 && time < 10){
			USART_SendData(USART2, flag);
			time++;
		}
		
		if(mode == 1 && time >= 10){
			mode++;
		}
	}
	
	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) {
		if(mode == 0){
			time = 0;
			flag = (unsigned char)USART_ReceiveData(USART2);
			mode = 1;
		}
		
		if(mode == 2){
			if(USART_ReceiveData(USART2) == flag){ mode = 0; }
		}
	}	
}