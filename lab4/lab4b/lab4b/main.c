//lab4b
#include<avr/io.h>

unsigned char receive()
{
	while(!(UCSR0A&(1<<RXC0))); //receive a char is complete, receive char from serial port()
	return UDR0;
}

void send(unsigned char s)
{
	while(!(UCSR0A&(1<<UDRE0))); //send a char to terminal
	UDR0 = s;
}

int main(void)
{
	UCSR0B = (1<<TXEN0) | (1<<RXEN0); //Transmitter Enable and Receiver Enable
	UCSR0C = (1<<UCSZ01) | (1<<UCSZ00); //8bits, set the char size
	UBRR0 = 0x67; //set band rate,(16MHz / (16 *(9600))) – 1)
	
	unsigned char send_word1[14] = "We Are Ready! ";
	unsigned char send_word2[5] = "Bye! ";
	unsigned char state = 0;
	
	for (unsigned char i=0;i<14;i++)
	send(send_word1[i]);
	
	while(1)
	{
		if(receive()=='H' && state==0)
		{
			state=1;
		}
		if(receive()=='i' && state==1)
		{
			for (unsigned char i=0;i<5;i++)
			send(send_word2[i]);
			state=0;
		}
	}
}