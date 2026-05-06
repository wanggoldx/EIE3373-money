/*
 * lab2C.c
 *
 * Created: 6/10/2022 12:30:31 pm
 * Author : 21100151d
 */ 

#include <avr/io.h>
int main()
{
	DDRC = 0xFF;
	DDRD = 0x00;

	TCNT0=0x00;
	OCR0A = 0x02;
	TCCR0A=0x02;
	TCCR0B=0x06;
	PORTD=0x10;
	while(1)
	{
		while((TIFR0&(1<<OCF0A))==0);
		PORTC ^=(1<<0);
		TIFR0=0x02;
	}
}
