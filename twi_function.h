/*
 * twi_function.h
 *
 * Created: 2025/4/3 14:34:10
 *  Author: Leo
 */ 


#ifndef TWI_FUNCTION_H_
#define TWI_FUNCTION_H_

void TWI_Init(void);
void TWI_Start(void);
void TWI_Stop(void);
void TWI_Write(unsigned char data);
unsigned char TWI_ReadAndAck(void);
unsigned char TWI_ReadAndNAck(void);
unsigned char TWI_Get_State(void);

#endif /* TWI_FUNCTION_H_ */