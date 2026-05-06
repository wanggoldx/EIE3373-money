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

//lab4c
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
	
	unsigned char input;
	
	while(1)
	{	
	if( !(UCSR0A & (1<<RXC0)) )
		{
			send('a');
		}
		else
		{
			input = UDR0;
			for(int i=0; i<10; i++){ send(input); }
			while(receive() != input);
		}
	}
}

//lab4d1
#include<avr/io.h>
#include<avr/interrupt.h>

unsigned char send_word1[14] = "We Are Ready! ";
unsigned char send_word2[5] = "Bye! ";
unsigned char mode = 0;
unsigned char state = 0;

ISR(USART_RX_vect)//receive a char is complete, receive char from serial port()
{
	if(mode==1)
	{
		if(UDR0 =='H' && state==0)
		{
			state=1;
		}
		if(UDR0 =='i' && state==1)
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
		for (unsigned char i=0;i<14;i++)
			UDR0 = send_word1[i];
		mode=1;
	}
	
	if(mode==2)
	{
		for (unsigned char i=0;i<5;i++)
			UDR0 = send_word2[i];
		mode=1;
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

//lab4d2
#include<avr/io.h>
#include<avr/interrupt.h>

unsigned char mode = 0;
unsigned char state = 0;
unsigned char input;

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
		for (unsigned char i=0;i<10;i++)
			UDR0 = input;
		mode=2;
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

