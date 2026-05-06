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