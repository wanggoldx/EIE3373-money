#include "avr/io.h"
#include "avr/interrupt.h"

//A set of traffic lights for cars (Light 3): PB0(red), PB1(yellow), PB2(green) (3 LEDs)
//A set of traffic lights for cars (Light 2): PB3(red), PB4(yellow), PB5(green) (3 LEDs)
//A set of traffic lights for people (Light 1): PC4(red), PC5(green) (2 LEDs)

unsigned char stage = 0;
unsigned char judge = 0;

int main (void)
{
	DDRB = 0xFF;
	DDRC = 0xFF;
	//DDRD = 0x00; //counter input PD4

	//PORTD = 0xFF;
	EICRA = 0x08;//falling edge for  INT1
	EIMSK = 0x02;;//enable external interrupt INT1
	
	TCNT1=0x00;
	OCR1A = 6250;//0.1s
	//OCR1A = 3D09;//1s
	TCCR1A=0x00;//CTC mode, timer, 1:256 prescaler
	TCCR1B=0x0C;
	TIMSK1 = 1<<OCIE1A; // enable interrupt
	
	sei();
	while(1)
	{
		if (judge == 1)
		{
			if (stage<50)
			{
				PORTC|=(1<<4);
				PORTB=0x21;
			}
			else if (stage>=50 && stage<60)
			{
				PORTC|=(1<<4);
				PORTB=0x11;
			}
			else if (stage>=60 && stage<70)
			{
				PORTC|=(1<<4);
				PORTB=0x09;
			}
			else if (stage>=70 && stage<80)
			{
				PORTC|=(1<<4);
				PORTB=0x0B;
			}
			else if (stage>=80 && stage<130)
			{
				PORTC|=(1<<5);
				PORTB=0x0C;
			}
			else if (stage>=130 && stage<140)
			{
				//flashing PORTC PC5 ?ISR
				PORTB=0x0A;
			}
			else if (stage>=140 && stage<150)
			{
				PORTC|=(1<<4);
				PORTB=0x09;
			}
			else if (stage>=150 && stage<160)
			{
				PORTC|=(1<<4);
				PORTB=0x19;
			}
		}
		else
		{
			PORTC=0x00;
			PORTB=0x00;
		}
	}
	
}

ISR (TIMER1_COMPA_vect)
{
	if (stage == 160)
	stage=0;
	else
	stage= stage+1;
	
	if(stage>=130 && stage<140)
	{
		PORTC ^= 1<<5;
	}
}

ISR (INT1_vect)
{
	if (judge == 0)
	{
		judge = 1;
	}
	else
	{
		judge = 0;
	}
}

