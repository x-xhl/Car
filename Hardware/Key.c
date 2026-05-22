#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "Key.h"
#include "PWM.h"
#include "LED.h"

extern u8 s1;
extern u8 n1;
extern u8 s2;
extern u8 n2;
extern u8 lable1;

void Key_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

 	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOC,ENABLE);//使能PORTA,PORTC时钟

	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);//关闭jtag，使能SWD，可以用SWD模式调试
	
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_15;//PA15
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; //设置成上拉输入
 	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA15
	
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_5;//PC5
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; //设置成上拉输入
 	GPIO_Init(GPIOC, &GPIO_InitStructure);//初始化GPIOC5
 
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_0;//PA0
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD; //PA0设置成输入，默认下拉	  
	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.0
}

u8 KEY_Scan(u8 mode)
{	 
	static u8 key_up=1;//按键按松开标志
	if(mode)key_up=1;  //支持连按		  
	if(key_up&&(KEY0==0||KEY1==0||WK_UP==1))
	{
		Delay_ms(10);//去抖动 
		key_up=0;
		if(KEY0==0)return KEY0_PRES;
		else if(KEY1==0)return KEY1_PRES;
		else if(WK_UP==1)return WKUP_PRES; 
	}else if(KEY0==1&&KEY1==1&&WK_UP==0)key_up=1; 	     
	return 0;// 无按键按下
}

void Key_Control(void)
{
	u8 t=0;
	t=KEY_Scan(0);		//得到键值
		switch(t)
		{				 
			case KEY0_PRES:
				s1 = 1;
			  n1 = 0;
			  s2 = 1;
			  n2 = 0;
				break;
			case KEY1_PRES:
//				s1 = 0;
//			  n1 = 1;
//			  s2 = 0;
//			  n2 = 1;
			    lable1 =2;
			    LED1_ON();
				break;
			case WKUP_PRES:				
				Tim5_PWM4_SetCompare(162);
				break;
			default:
				Delay_ms(10);	
		} 
}
