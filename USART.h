/*
 * USART.h
 *
 * Created: 2025/5/4 10:55:28
 *  Author: Leo
 */ 


#ifndef USART_H_
#define USART_H_


void USART_Init(void);
void USART_Receive(void);
void USART_Send(unsigned char Temperature, unsigned char Humidity);
void USART_TIM0_Init();

#endif /* USART_H_ */