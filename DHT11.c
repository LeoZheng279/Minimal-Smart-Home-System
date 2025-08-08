/*
 * DHT11.c
 *
 * Created: 2025/4/10 17:07:45
 *  Author: Leo
 */ 

#ifndef F_CPU
#define F_CPU 1000000UL

#endif
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

unsigned char DHT11_ReadByte(void)
{
	unsigned char onebit, oneByte=0;
	unsigned char i, overflowCounter;
	for(i=0; i<8; i++)
	{
		overflowCounter=1;
		while((PINC & (1<<PINC0))==0)
		{
			overflowCounter++;
			if(overflowCounter==0) break;
		}
		_delay_us(30);
		onebit = 0;
		if ((PINC & (1<<PINC0))!=0)
		{
			onebit=1;
		}
		overflowCounter=1;
		while((PINC & (1<<PINC0))!=0)
		{
			overflowCounter++;
			if(overflowCounter==0) break;
		}
		oneByte <<= 1;
		oneByte |= onebit;
	}
	return oneByte;
}

void DHT11_Run(unsigned char *Data)
{
	unsigned char overflowCounter;
	cli();
	DDRC |= (1<<DDRC0); // 输出
	PORTC &= ~(1<<PORTC0); _delay_ms(20); // Start
	PORTC |= (1<<PORTC0); _delay_us(30); // 示例中为20
	DDRC &= ~(1<<DDRC0); _delay_us(20); // 等待响应
	if((PINC & (1<<PINC0)) != 0) return;
	overflowCounter = 1;
	while((PINC & (1<<PINC0))==0)
	{
		overflowCounter++;
		if(overflowCounter==0) break;
	}
	overflowCounter = 1;
	while((PINC & (1<<PINC0))!=0)
	{
		overflowCounter++;
		if(overflowCounter==0) break;
	}
	for(overflowCounter=0; overflowCounter<5; overflowCounter++)
	{
		Data[overflowCounter] = DHT11_ReadByte();
	}
	sei();
}