#include <avr/io.h>
int main(void)
{
	DDRD = 0xFF;
	while(1)
	{
		PORTD = 0x55;
	}
}