//lab4d2
#include<avr/io.h>
#include<avr/interrupt.h>

unsigned char mode = 0;
unsigned char state = 0;
unsigned char input;
unsigned char print;

ISR(USART_RX_vect)//receive a char is complete, receive char from serial port()
{
	if(mode==0)
	{
		input = UDR0;
		mode=1;
	}
	if(mode==2 && UDR0 == input)
	{
		mode=0;
	}
}

ISR(USART_UDRE_vect)//send a char to terminal
{
	if(mode==0)
	{
		UDR0 = 'a';
	}
	if(mode==1)
	{
		if(print<10)
		{
			UDR0 = input;
			print=print+1;
		}
		else
		{
			mode=2;
			print=0;
		}
	}
}

int main(void)
{
	UCSR0B = (1<<TXEN0) | (1<<RXEN0) |(1<<RXCIE0)|(1<<UDRIE0); //Transmitter Enable and Receiver Enable and interrupt enable
	UCSR0C = (1<<UCSZ01) | (1<<UCSZ00); //8bits, set the char size
	UBRR0 = 0x67; //set band rate,(16MHz / (16 *(9600))) – 1)
	
	sei();
	while(1)
	{

	}
}
