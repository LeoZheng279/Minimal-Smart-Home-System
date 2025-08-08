/*
 * OLED_twi.h
 *
 * Created: 2025/4/28 20:58:23
 *  Author: Leo
 */ 


#ifndef OLED_TWI_H_
#define OLED_TWI_H_

void OLED_Init(void);
void OLED_WriteData(unsigned char Data);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t column, uint8_t line, unsigned char chr, unsigned char Size);
void OLED_ShowString(uint8_t column, uint8_t line, char *String,uint8_t Size);
void OLED_ShowNum(uint8_t column, uint8_t line, uint32_t num, uint8_t length, uint8_t Text_Size);
void OLED_ShowChinese(uint8_t column, uint8_t line, uint8_t no);

#endif /* OLED_TWI_H_ */