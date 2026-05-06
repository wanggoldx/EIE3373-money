/*
 * lab2A2.c
 *
 * Created: 29/9/2022 12:50:54 pm
 * Author : 21100151d
 */ 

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
