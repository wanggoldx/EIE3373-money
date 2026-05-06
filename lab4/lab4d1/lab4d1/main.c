//lab4d1
#include<avr/io.h>
#include<avr/interrupt.h>

unsigned char send_word1[14] = "We Are Ready! ";
unsigned char send_word2[5] = "Bye! ";
unsigned char mode = 0;
unsigned char state = 0;
unsigned char print = 0;

ISR(USART_RX_vect)//receive a char is complete, receive char from serial port()
{
	unsigned char temp = UDR0;
	if(mode==1)
	{
		if(temp =='H' && state==0)
		{
			state=1;
		}
		if(temp =='i' && state==1)
		{
			mode = 2;
			state=0;
		}
	}
}

ISR(USART_UDRE_vect)//send a char to terminal
{
	if(mode==0)
	{
		if(print<14)
		{
			UDR0 = send_word1[print];
			print=print+1;
		}
		else
		{
			print=0;
			mode=1;
		}
	}
	
	if(mode==2)
	{
		if(print<5)
		{
			UDR0 = send_word2[print];
			print=print+1;
		}
		else
		{
			mode=1;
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