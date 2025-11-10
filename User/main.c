#include "USART.h"
#include "Tim3.h"
#include "stdio.h"
#include "LCD.h"
#include "key.h"
#include "2048.h"
#include "SPI.h"
#include "FLASH.h"
#define size 10

int main(void)
{
	TIM3_Init();
	TIM3_Start();
	USART_Init();
	SPI_Init();
	FLASH_Init();
	// FLASH_WriteBytes(0, 0, 0, 0, "1235", 5);
	LCD_Init();
	LCD_luoxuan();
	Key_Init();
	App_2048_Init();
	while (1)
	{
		App_2048_Move();

	}
}

int fputc(int _ch, FILE *_File)
{
	USART_SendByte(_ch);
	return _ch;
}
