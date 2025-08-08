/*
 * MiniMatrix.c
 *
 * Created: 2025/5/15 19:26:50
 *  Author: Leo
 */ 

#ifndef F_CPU
#define F_CPU 1000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>

void MatrixKey_Init()
{
	DDRD |= (1<<DDRD2) | (1<<DDRD3);
	DDRD &= ~((1<<DDRD4) | 1<<DDRD5);
	PORTD |= (1<<PORTD2)|(1<<PORTD3)|(1<<PORTD4)|(1<<PORTD5);
}

unsigned char Matrix_Get(void)
{
	unsigned char keyNum, getNum;
	keyNum=5;
	PORTD = ~(1<<PORTD2);
	_delay_us(2);
	getNum = (PIND&0xf0)>>4;
	switch(getNum)
	{
		case 0x0e: keyNum = 0; break;
		case 0x0d: keyNum = 1; break;
	}
	while((PIND&0xf0)>>4 != 0x0f);
	
	PORTD = ~(1<<PORTD3);
	_delay_us(2);
	getNum = (PIND&0xf0)>>4;
	switch(getNum)
	{
		case 0x0e: keyNum = 2; break;
		case 0x0d: keyNum = 3; break;
	}
	while((PIND&0xf0)>>4 != 0x0f);
	
	return keyNum;
}