/*
 * USART.c
 *
 * Created: 2025/5/4 10:48:51
 *  Author: Leo
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#ifndef F_CPU
#define F_CPU 1000000UL
#endif
#include <util/delay.h>
#include "OLED_twi.h"

unsigned char command_data[3] = {0, 0, 0}, command_count = 2;

void USART_Init(void)
{
	
	UCSRC = 0x80;
	UBRRH = 0; UBRRL = 12; // 4800bps
	UCSRB = (1<<RXEN) | (1<<TXEN);
	UCSRC = (1<<URSEL) | (3<<UCSZ0);
}

// 测试时使用的接收函数，实际运行时没用
void USART_Receive(void)
{
	if(UCSRA & (1<<RXC))
	{
		command_data[command_count] = UDR;
		command_count--;
	}
	
	if(command_count<1)
	{
		switch(command_data[2])
		{
			case 0x5c:
			OLED_ShowNum(104, 2, command_data[1], 2, 16); break;
			case 0xc1:
			break;
			case 0x5d:
			OLED_ShowNum(104, 2, command_data[1], 2, 16); break;
			case 0xc3:
			break;
		}
		while (!(UCSRA & (1<<UDRE)));
		UDR = 'O';
		while (!(UCSRA & (1<<UDRE)));
		UDR = 'K';
		command_count=2;
	}
	_delay_ms(1);
}

void USART_Send(int Temperature, int Humidity) // 发送温湿度数据
{
	while (!(UCSRA & (1<<UDRE)));
	UDR = Temperature;
	while (!(UCSRA & (1<<UDRE)));
	UDR = Humidity;
}


void USART_TIM0_Init()
{
	 DDRC |= (1<<DDRC0); // 设置 PC0 为输出
	 TCCR0 = (1<<CS02) | (1<<CS00); // 分频 1024
	 TCNT0 = 0;
	 TIMSK |= (1<<TOIE0); // 启用 Timer0 溢出中断

}