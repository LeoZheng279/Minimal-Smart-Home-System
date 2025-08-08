/*
 * FinalProject.c
 *
 * Created: 2025/5/3 10:49:27
 * Author : Leo
 */ 
#define FAN_ON_TEMPERATURE 30 //风扇启动温度

#include <avr/io.h>
#include "DHT11.h"
#ifndef F_CPU
#define F_CPU 1000000UL
#endif
#include <util/delay.h>
#include <avr/interrupt.h>
#include "OLED_twi.h"
#include "LightSensor.h"
#include "Motor.h"
#include "USART.h"
#include "MiniMatrix.h"

void DHT11_Display(unsigned char *DHT11_Data);
unsigned char Temperature, Humidity;
volatile uint8_t overflow_count = 0;
unsigned char overflow_flag=0, S_Flag=0;
unsigned char KeyNum, keyscan_flag=5;
int fan_speed=90;

int main(void)
{
    // 储存温湿度数据
	unsigned char DHT11_Data[] = {0};
	// 储存光照强度
	char ADC_Data[8];
	// 初始化
	
	MatrixKey_Init();
	TCCR2 = (1<<CS22)|(1<<CS21)|(1<<CS20); // 1024分频
	TCNT2 = 256-20; // 约20ms溢出一次（1MHz时钟）
	TIMSK |= (1<<TOIE2); // 允许TIMER2溢出中断
	unsigned char LED_Auto=0, FAN_Auto=0;
	
	USART_Init();
	USART_TIM0_Init();
	Light_DOInit();
	DDRB |= (1<<DDRB2);
	Motor_Init();
	OLED_Init();
	OLED_Clear();
	sei(); // 启用全局中断
    while (1) 
    {
		DHT11_Run(DHT11_Data);
		Temperature = DHT11_Data[2];
		Humidity = DHT11_Data[0];
		DHT11_Display(DHT11_Data);
		ADC_Run(ADC_Data);
		OLED_ShowString(0, 4, "ADC Data:", 16);
		OLED_ShowString(72, 4, ADC_Data, 16);
		
		//KeyNum = Matrix_Get();
		if (keyscan_flag==0)
		{
			LED_Auto++;
			if(LED_Auto==3)
				LED_Auto=0;
		}
		else if (keyscan_flag==1)
		{
			FAN_Auto++;
			if(FAN_Auto==3)
				FAN_Auto=0;
		}
		else if(keyscan_flag==2 && FAN_Auto==2)
		{
			fan_speed += 10;
			if(fan_speed>200)
			{
				fan_speed-=10;
			}
		}
		else if (keyscan_flag==3 && FAN_Auto==2)
		{
			fan_speed -= 10;
			if(fan_speed<0)
			{
				fan_speed+=10;
			}
		}
		keyscan_flag=5;
		
		if(LED_Auto==1)
		{
			PORTB &= ~(1<<PORTB2);
			OLED_ShowString(64, 6, "LED%ON ", 16);
		}
		else if (LED_Auto==0)
		{
			if(PINC & (1<<PINC2))
			{
				PORTB &= ~(1<<PORTB2);
				OLED_ShowString(64, 6, "LED ON ", 16);
			}
			else
			{
				PORTB |= (1<<PORTB2);
				OLED_ShowString(64, 6, "LED OFF", 16);
			}
		}
		else
		{
			PORTB |= (1<<PORTB2);
			OLED_ShowString(64, 6, "LED%OFF", 16);
		}
		
		if(FAN_Auto==1)
		{
			OCR1A = 0;
			OLED_ShowString(0, 6, "FAN%OFF", 16);
		}
		else if (FAN_Auto==2)
		{
			OCR1A = fan_speed;
			OLED_ShowString(0, 6, "FAN%   ", 16);
			OLED_ShowNum(32, 6, OCR1A, 3,  16);
		}
		else
		{
			if (Temperature>=FAN_ON_TEMPERATURE)
			{
				OCR1A = 90;
				OLED_ShowString(0, 6, "FAN ON ", 16);
			}
			else
			{
				OCR1A = 0;
				OLED_ShowString(0, 6, "FAN OFF", 16);
			}
		}
		// USART_Receive();
		if(overflow_flag==1)
		{
			USART_Send(Temperature, Humidity);
			overflow_flag=0;
			if(!S_Flag) // 添加闪烁字符，闪烁一次代表发送一次
			{
				OLED_ShowChar(112, 0, '*', 16);
				S_Flag=1;
			}
			else
			{
				OLED_ShowChar(112, 0, ' ', 16);
				S_Flag=0;
			}
		}
    }
}

// 显示温湿度的函数
void DHT11_Display(unsigned char *DHT11_Data)
{
	if(DHT11_Data[4] == DHT11_Data[0]+DHT11_Data[1]+DHT11_Data[2]+DHT11_Data[3])
	{
		OLED_ShowString(0, 0, "Temperature:", 16);
		OLED_ShowChar(96, 0, DHT11_Data[2]/10+'0', 16);
		OLED_ShowChar(104, 0, DHT11_Data[2]%10 + '0', 16);
		OLED_ShowString(0, 2, "Humidity:", 16);
		OLED_ShowChar(96, 2, DHT11_Data[0]/10+'0', 16);
		OLED_ShowChar(104, 2, DHT11_Data[0]%10 + '0', 16);
	}
}

// 中断函数，用于计时，每秒溢出一次，溢出时向电脑发送数据
ISR(TIMER0_OVF_vect)
{
	 overflow_count++;
	 if (overflow_count >= 6) // 约 0.262s * 4 ≈ 1.048s
	 {
		 overflow_count=0;
		 overflow_flag=1;
	 }
}

ISR(TIMER2_OVF_vect)
{
	TCNT2 = 256-20; // 重装计数器
	KeyNum = Matrix_Get();
	if(KeyNum!=5)
	{
		keyscan_flag=KeyNum;
	}
}
