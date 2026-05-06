//lab4a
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
	UBRR0 = 0xCF; //set band rate,(16MHz / (16 *(4800))) – 1)
	
	unsigned char word;
	
	while(1)
	{
		word = receive();
		send(word);
	}
}
