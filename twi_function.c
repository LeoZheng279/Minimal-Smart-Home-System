/*
 * twi_function.c
 *
 * Created: 2025/4/3 14:34:29
 *  Author: Leo
 */ 

#include <util/twi.h>
#include <avr/io.h>

// TWI≥ı ºªØ
void TWI_Init(void)
{
	DDRC &= ~((1<<DDRC4) | (1<<DDRC5));
	PORTC |= (1<<PORTC4) | (1<<PORTC5);
	TWSR = 0x00;
	TWBR = 0x02;
	TWCR = (1<<TWEN);
}

void TWI_Start(void)
{
	TWCR = (1<<TWINT) | (1<<TWSTA) | (1<<TWEN);
	while (!(TWCR&(1<<TWINT)));
}

void TWI_Stop(void)
{
	TWCR = (1<<TWINT) | (1<<TWSTO) | (1<<TWEN);
}

void TWI_Write(unsigned char data)
{
	TWDR = data;
	TWCR = (1<<TWINT) | (1<<TWEN);
	while (!(TWCR&(1<<TWINT)));
}

unsigned char TWI_ReadAndAck(void)
{
	TWCR = (1<<TWINT) | (1<<TWEN) | (1<<TWEA);
	while (!(TWCR&(1<<TWINT)));
	return TWDR;
}


unsigned char TWI_ReadAndNAck(void)
{
	TWCR = (1<<TWINT) | (1<<TWEN);
	while (!(TWCR&(1<<TWINT)));
	return TWDR;
}

unsigned char TWI_Get_State(void)
{
	unsigned char status;
	status = TWSR & 0xF8;
	return status;
}