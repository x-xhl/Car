#include "stm32f10x.h"                  // Device header

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC|RCC_APB2Periph_GPIOD, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	GPIO_SetBits(GPIOC, GPIO_Pin_4 | GPIO_Pin_5);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;	    		 //LED1-->PE.5 端口配置, 推挽输出
  GPIO_Init(GPIOD, &GPIO_InitStructure);	  				 //推挽输出 ，IO口速度为50MHz
  GPIO_SetBits(GPIOD,GPIO_Pin_2); 						 //PE.5 输出高 
}

void LED1_ON(void)
{
	GPIO_ResetBits(GPIOD,GPIO_Pin_2);
}

void LED1_OFF(void)
{
	GPIO_SetBits(GPIOD,GPIO_Pin_2);
}

void LED1_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOD,GPIO_Pin_2) == 0)
	{
		GPIO_SetBits(GPIOD,GPIO_Pin_2);
	}
	else
	{
		GPIO_ResetBits(GPIOD,GPIO_Pin_2);
	}
}

void LED2_ON(void)
{
	GPIO_ResetBits(GPIOC, GPIO_Pin_5);
}

void LED2_OFF(void)
{
	GPIO_SetBits(GPIOC, GPIO_Pin_5);
}

void LED2_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_5) == 0)
	{
		GPIO_SetBits(GPIOC, GPIO_Pin_5);
	}
	else
	{
		GPIO_ResetBits(GPIOC, GPIO_Pin_5);
	}
}
