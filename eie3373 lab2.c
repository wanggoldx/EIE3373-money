//lab2 A1
#include <avr/io.h>

void T0Delay();
int main()
{
  DDRB = 0xFF; //PORTB output port
  while(1)
  {
    T0Delay(); //Timer 0, Normal mode
    PORTB = PORTB ^ 0x01; //toggle PORTB.0
  }
}
void T0Delay()
{
  for (unsigned int i=0;i<=60;i++)
  {
    TCNT0 = 0; //load TCNT0
  	TCCR0A = 0x00;
    TCCR0B = 0x05; //Timer 0, Normal mode, 1 : 1024 prescaler
    while ((TIFR0&(1<<TOV0))==0); //wait for TOV0 to roll over
    TCCR0A = 0; //turn off Timer 0
  	TCCR0B = 0;
    TIFR0 = 0x1; //clear TOV0
  }
}

//lab2 A2
#include <avr/io.h>

void T0Delay();
int main()
{
  DDRB = 0xFF; //PORTB output port
  while(1)
  {
    T0Delay(); //Timer 0, CTC mode
    PORTB = PORTB ^ 0x01; //toggle PORTB.0
  }
}
void T0Delay()
{
  for (unsigned int i=0;i<=60;i++)
  {
    OCR0A = 0xFF; 
  	TCCR0A = 0x02;
    TCCR0B = 0x05; //Timer 0, Normal mode, 1 : 1024 prescaler
    while((TIFR0&(1<<OCF0A))==0); //wait for TOV0 to roll ove
    TCCR0A = 0; //turn off Timer 0
  	TCCR0B = 0;
    TIFR0 = 0x02; //clear TOV0
  }
}

//lab2 B1
#include <avr/io.h>

void delay(unsigned int);
void oneeightsec(unsigned int k);
//A set of traffic lights for cars (Light 3): PB0(red), PB1(yellow), PB2(green) (3 LEDs)
//A set of traffic lights for cars (Light 2): PB3(red), PB4(yellow), PB5(green) (3 LEDs)
//A set of traffic lights for people (Light 1): PC4(red), PC5(green) (2 LEDs)

int main()
{
	DDRB = 0xFF; //PORTB output port
	DDRC = 0xFF;
	while(1)
	{
		PORTC=0x10;
		PORTB=0x21;

		delay(5);

		PORTC=0x10;
		PORTB=0x11;

		delay(1);

		PORTC=0x10;
		PORTB=0x09;

		delay(1);

		PORTC=0x10;
		PORTB=0x0B;

		delay(1);

		PORTC=0x20;
		PORTB=0x0C;

		delay(5);

		PORTB=0x0A;
		PORTC=0x20;
		oneeightsec(1);
		PORTC=0x00;
		oneeightsec(1);
		PORTC=0x20;

		delay(1);

		PORTC=0x10;
		PORTB=0x09;

		delay(1);

		PORTC=0x10;
		PORTB=0x19;

		delay(1);
	}
}

void delay(unsigned int k)
{
	for (unsigned int j=0; j < k; j++ ){
		for (unsigned int i=0;i<62;i++) {
			TCNT0 = 0x04; //load TCNT0
			TCCR0A = 0x00;
			TCCR0B = 0x05; //Timer 0, Normal mode, 1 : 1024 prescaler
			while ((TIFR0&(1<<TOV0))==0); //wait for TOV0 to roll over
			TCCR0A = 0; //turn off Timer 0
			TCCR0B = 0;
			TIFR0 = 0x1; //clear TOV0
		}
	}
}

void oneeightsec(unsigned int k)
{
	for (unsigned int j=0; j < k; j++ ){
		for (unsigned int i=0;i<31;i++) {
			TCNT0 = 0xC1; //load TCNT0
			TCCR0A = 0x00;
			TCCR0B = 0x05; //Timer 0, Normal mode, 1 : 1024 prescaler
			while ((TIFR0&(1<<TOV0))==0); //wait for TOV0 to roll over
			TCCR0A = 0; //turn off Timer 0
			TCCR0B = 0;
			TIFR0 = 0x1; //clear TOV0
		}
	}
}

//lab2 B2
#include <avr/io.h>

void delay(unsigned int);
void oneeightsec(unsigned int k);
//A set of traffic lights for cars (Light 3): PB0(red), PB1(yellow), PB2(green) (3 LEDs)
//A set of traffic lights for cars (Light 2): PB3(red), PB4(yellow), PB5(green) (3 LEDs)
//A set of traffic lights for people (Light 1): PC4(red), PC5(green) (2 LEDs)

int main()
{
	DDRB = 0xFF; //PORTB output port
	DDRC = 0xFF;
	while(1)
	{
		PORTC=0x10;
		PORTB=0x21;

		delay(5);

		PORTC=0x10;
		PORTB=0x11;

		delay(1);

		PORTC=0x10;
		PORTB=0x09;

		delay(1);

		PORTC=0x10;
		PORTB=0x0B;

		delay(1);

		PORTC=0x20;
		PORTB=0x0C;

		delay(5);

		PORTB=0x0A;
		PORTC=0x20;
		oneeightsec(1);
		PORTC=0x00;
		oneeightsec(1);
		PORTC=0x20;

		delay(1);

		PORTC=0x10;
		PORTB=0x09;

		delay(1);

		PORTC=0x10;
		PORTB=0x19;

		delay(1);
	}
}

void delay(unsigned int k)
{
	for (unsigned int j=0; j < k; j++ ){
		for (unsigned int i=0;i<62;i++) {
			OCR0A = 0xFF;
			TCCR0A = 0x02;
			TCCR0B = 0x05; //Timer 0, Normal mode, 1 : 1024 prescaler
			while((TIFR0&(1<<OCF0A))==0); //wait for TOV0 to roll ove
			TCCR0A = 0; //turn off Timer 0
			TCCR0B = 0;
			TIFR0 = 0x02; //clear TOV0
		}
	}
}

void oneeightsec(unsigned int k)
{
	for (unsigned int j=0; j < k; j++ ){
		for (unsigned int i=0;i<31;i++) {
			OCR0A = 0xC1;
			TCCR0A = 0x02;
			TCCR0B = 0x05; //Timer 0, Normal mode, 1 : 1024 prescaler
			while((TIFR0&(1<<OCF0A))==0); //wait for TOV0 to roll ove
			TCCR0A = 0; //turn off Timer 0
			TCCR0B = 0;
			TIFR0 = 0x02; //clear TOV0
		}
	}
}

//lab2 C
#include <avr/io.h>
int main()
{
  	//dont't set PD4
  	DDRC = 0xFF;
  	PORTB= 0x00; 
  	while(1)
    {
      TCCR0A=0x02;
      TCCR0B=0x07;
      TCNT0=0x00;
      OCR0A = 0x02;
      while((TIFR0&(1<<OCF0A))==0);
      PORTC ^=(1<<PC0);
      TCCR0A = 0x00;
	  TCCR0B = 0x00;
      TIFR0=0x02;
    }
  
}
