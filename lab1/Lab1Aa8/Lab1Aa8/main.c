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
