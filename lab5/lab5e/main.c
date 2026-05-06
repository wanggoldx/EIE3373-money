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