/*
 * OLED_twi.c
 *
 * Created: 2025/4/28 20:58:10
 *  Author: Leo
 */ 

#include <avr/io.h>
#include "twi_function.h"
#include <avr/interrupt.h>
#include "oledfont.h"
#include <avr/pgmspace.h>
#define Max_Column 128

#ifndef F_CPU
#define F_CPU 1000000UL
#endif
#include <util/delay.h>

void OLED_WriteCommand(unsigned char Command)
{
	cli();
	TWI_Start();
	TWI_Write(0x78);
	TWI_Write(0x00);         // 写命令，0x00 = 后面是命令
	TWI_Write(Command);
	TWI_Stop();
	sei();
}

void OLED_WriteData(unsigned char Data)
{
	cli();
	TWI_Start();
	TWI_Write(0x78);
	TWI_Write(0x40);
	TWI_Write(Data);
	TWI_Stop();
	sei();
}

void OLED_Init(void) {
	_delay_ms(100); // 等待OLED稳定上电

	OLED_WriteCommand(0xAE); // 关闭显示
	OLED_WriteCommand(0xD5); // 设置显示时钟分频比/振荡器频率
	OLED_WriteCommand(0x80);

	OLED_WriteCommand(0xA8); // 设置多重复用比率
	OLED_WriteCommand(0x3F); // 1/64

	OLED_WriteCommand(0xD3); // 设置显示偏移
	OLED_WriteCommand(0x00);

	OLED_WriteCommand(0x40); // 设置显示起始行（0）

	OLED_WriteCommand(0x8D); // 使能电荷泵
	OLED_WriteCommand(0x14);

	OLED_WriteCommand(0x20); // 设置内存地址模式
	OLED_WriteCommand(0x00); // 水平寻址模式

	OLED_WriteCommand(0xA1); // 段重定向设置：列地址127映射到SEG0
	OLED_WriteCommand(0xC8); // COM扫描方向：从COM[N-1]到COM0

	OLED_WriteCommand(0xDA); // 设置COM引脚硬件配置
	OLED_WriteCommand(0x12);

	OLED_WriteCommand(0x81); // 设置对比度控制
	OLED_WriteCommand(0xCF);

	OLED_WriteCommand(0xD9); // 设置预充电周期
	OLED_WriteCommand(0xF1);

	OLED_WriteCommand(0xDB); // 设置VCOMH取消选择电平
	OLED_WriteCommand(0x40);

	OLED_WriteCommand(0xA4); // 整屏亮点关（跟随RAM内容显示）
	OLED_WriteCommand(0xA6); // 正常显示（A7反转）

	OLED_WriteCommand(0xAF); // 打开显示
}

void OLED_Clear(void) // OLED清屏
{
	unsigned char page, column;
	for(page = 0; page<8; page++)
	{
		OLED_WriteCommand(0xB0 + page);
		OLED_WriteCommand(0x02);
		OLED_WriteCommand(0x10);
		
		for (column = 0; column<128; column++)
		{
			OLED_WriteData(0x00);
		}
	}
}

void OLED_Set_Pos(unsigned char x, unsigned char y) // OLED设置坐标
{
	OLED_WriteCommand(0xb0+y);
	OLED_WriteCommand((((x+2)&0xf0)>>4)|0x10);
	OLED_WriteCommand(((x+2)&0x0f));
}

void OLED_ShowChar(uint8_t column, uint8_t line, unsigned char chr, unsigned char Size) // 显示字符
{
	unsigned char c=0, i=0;
	c=chr - ' ';//得到偏移后的值
	if(column>Max_Column-1){column=0;line=line+2;}
	if (Size==16)
	{
		OLED_Set_Pos(column, line);
		for(i=0;i<8;i++)
		OLED_WriteData(pgm_read_byte(&F8X16[c*16+i]));
		OLED_Set_Pos(column, line+1);
		for(i=0;i<8;i++)
		OLED_WriteData(pgm_read_byte(&F8X16[c*16+i+8]));
	}
	else
	{
		OLED_Set_Pos(column, line);
		for(i=0;i<6;i++)
		OLED_WriteData(pgm_read_byte(&F6x8[c*6+i]));
	}
}

void OLED_ShowString(uint8_t column, uint8_t line, char *String,uint8_t Size) // 显示字符串
{
	unsigned char index=0;
	while(String[index] != 0)
	{
		OLED_ShowChar(column, line, String[index], Size);
		column += 8;
		if(column>120)
		{
			column=0, line+=2;
		}
		index++;
	}
}

uint32_t OLED_Pow(uint8_t m, uint8_t n) // 求次方的函数
{
	uint32_t result=1;
	while(n--) result *= m;
	return result;
}

void OLED_ShowNum(uint8_t column, uint8_t line, uint32_t num, uint8_t length, uint8_t Text_Size) // 显示数字
{
	uint8_t t, temp, enshow=0;
	for(t=0; t<length; t++)
	{
		temp = (num/OLED_Pow(10, length-t-1))%10;
		if(enshow==0 && t<(length-1)) // 用于补全开头的空格
		{
			if(temp==0)
			{
				OLED_ShowChar(column+(Text_Size/2)*t, line, ' ', Text_Size);
				continue;
			}
			else
				enshow=1;
		}
		OLED_ShowChar(column+(Text_Size/2)*t, line,temp+'0', Text_Size);
	}
	
}

/* MY VERSION
for (t=0; t<length; t++)
{
	temp = (num/OLED_Pow(10, length-t-1));
	OLED_ShowChar(column+(Text_Size/2)*t, line, temp+'0', Text_Size);
	num -= temp*OLED_Pow(10, length-t-1);
}
*/



void OLED_ShowChinese(uint8_t column, uint8_t line, uint8_t no) // 显示我的名字
{
	uint8_t t;
	
	OLED_Set_Pos(column, line);
	for(t=0; t<32; t++)
		OLED_WriteData(pgm_read_byte(&Hzk[4*no][t]));
		
	OLED_Set_Pos(column, line+1);
	for(t=0; t<32; t++)
		OLED_WriteData(pgm_read_byte(&Hzk[4*no+1][t]));
		
	OLED_Set_Pos(column, line+2);
	for(t=0; t<32; t++)
		OLED_WriteData(pgm_read_byte(&Hzk[4*no+2][t]));
		
	OLED_Set_Pos(column, line+3);
	for(t=0; t<32; t++)
		OLED_WriteData(pgm_read_byte(&Hzk[4*no+3][t]));
}