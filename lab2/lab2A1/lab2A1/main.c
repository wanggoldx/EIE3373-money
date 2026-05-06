//lab2A1.c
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


