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