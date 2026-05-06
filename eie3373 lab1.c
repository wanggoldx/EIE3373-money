//a7
#include <avr/io.h>
int main(void)
{
	DDRD = 0xFF;
	while(1)
	{
		PORTD = 0x55;
	}
}

//a8
#include <avr/io.h>
int main()
{
	unsigned int i,j;
	DDRD = 0xFF;
	while(1)
	{
		PORTD = 0x55;
		for(i=0; i<4000; i++)
		{
			for(j=0; j<1000; j++);
		}
		PORTD = 0xAA;
		for(i=0; i<4000; i++)
		{
			for(j=0; j<1000; j++);
		}
	}
}

//b1
#include <avr/io.h>
int main(void)
{
	DDRB = 0x00;
	DDRD = 0xFF;
	PORTB = 0x01;
	while(1)
	{
		if ((PINB&(1<<0)))
			PORTD = 0xFF;
		else 
			PORTD = 0x00;
	}
}

//b2
#include <avr/io.h>
int main(void)
{
	DDRB = 0x00;
	DDRD = 0xFF;
	PORTB = 0x01;
	unsigned char state;
	unsigned int i,j;
	state=0;
	while(1)
	{
		if ((PINB&(1<<0))&&(state==0))
		state=1;
		else if ((PINB&(1<<0))&&(state==1))
		state=0;
		
		if (state==1)
		PORTD = 0xFF;
		else if (state==0)
		PORTD = 0x00;
		for(i=0; i<4000; i++)
		{
			for(j=0; j<500; j++);
		}
	}
}