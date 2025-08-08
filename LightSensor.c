/*
 * LightSensor.c
 *
 * Created: 2025/5/3 11:20:10
 *  Author: Leo
 */ 

#ifndef F_CPU
#define F_CPU 1000000UL
#endif
#include <avr/io.h>
#include <util/delay.h>

void ADC_Init(unsigned char ADC_Channel)
{
	ADMUX = (1<<REFS0) | (0x0f & ADC_Channel);
	ADCSRA = (1<<ADEN) | (1<<ADFR) | (1<<ADPS1) | (1<<ADPS0);
	ADCSRA |= (1<<ADSC);
}

void ADC_Run(char *uc_display)
{
	unsigned char ADC_DataHigh, ADC_DataLow;
	float DistanceResult;
	unsigned char i, uc_int;
	// char uc_display[8], uc_DOdisplay[8];
	
	ADC_Init(3);
	while(!(ADCSRA&(1<<ADIF)));
	ADC_DataLow = ADCL; ADC_DataHigh=ADCH; // 必须先读低位，再读高位
	DistanceResult = ADC_DataHigh*256 + ADC_DataLow;
	DistanceResult *= 5.0/1024.0; // 参考ADC的转换公式
	for (i=0; i<8; i++)
	{
		uc_display[i] = 0x20;
	}
	
	uc_int = (unsigned char)DistanceResult;
	DistanceResult -= uc_int;
	i=1;
	uc_display[2] = 0x30;
	// 从小数点左侧开始写整数部分
	while(uc_int>0 && i > 0)
	{
		uc_display[i--] = uc_int%10 + 0x30;
		uc_int /= 10;
	}
	uc_display[2] = '.';
	i=3;
	// 从小数点右侧开始写小数部分
	while(DistanceResult>0 && i<7)
	{
		DistanceResult *= 10;
		uc_int = (unsigned char) DistanceResult;
		DistanceResult -= uc_int;
		uc_display[i++] = uc_int + '0';
	}
	uc_display[6] = 0;
}

void Light_DOInit()
{
	DDRC &= ~(1<<DDRC2);
	PORTC |= (1<<DDRC2);
}
