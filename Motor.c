/*
 * Motor.c
 *
 * Created: 2025/5/3 11:54:21
 *  Author: Leo
 */ 

#ifndef F_CPU
#define F_CPU 1000000UL
#endif

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

void Motor_Init()
{
	DDRB |= (1<<DDRB1);
	ICR1 = 200; OCR1A = 90;
	TCCR1A |= (1<<COM1A1); // 管脚切换方式
	TCCR1B |= (1<<WGM13) | (1<<CS11);
	// TIMSK |= (1<<TOIE1); // 开启溢出中断，便于修改转速
}