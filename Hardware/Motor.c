#include "stm32f10x.h"
#include "PWM.h"

u8 s1 = 0;
u8 n1 = 0;
u8 s2 = 0;
u8 n2 = 0;
extern u32 time2_init_i;

void Motor1_Control(void)
{
	if(s1 == 0 && n1 == 1 && time2_init_i <= 1000660 && time2_init_i >= 1000420)//倒车帮助刹车1
	{
	  Tim2_PWM2_SetCompare(90);//PA1
	  Tim2_PWM3_SetCompare(0);//PA2
	}
	else if(s1 == 1 && n1 == 0 && time2_init_i >= 1005020 && time2_init_i <= 1005230)//倒车帮助刹车2
	{
		Tim2_PWM2_SetCompare(0);//PA1
	  Tim2_PWM3_SetCompare(100);//PA2
	}
	else if(s1 == 1 && n1 == 0 && time2_init_i >= 1010170 && time2_init_i <= 1012900)//倒车出库
	{
		Tim2_PWM2_SetCompare(0);//PA1
		Tim2_PWM3_SetCompare(80);//PA2
	}
	else if(s1 == 0 && n1 == 1 && time2_init_i >= 2000300 && time2_init_i <= 2000450)//侧方帮助刹车1
	{
		Tim2_PWM2_SetCompare(50);//PA1
	  Tim2_PWM3_SetCompare(0);//PA2
	}
	else if(s2 == 0 && n2 == 1 && time2_init_i >= 2004750 && time2_init_i <= 2005670)//侧方入库
	{
		Tim2_PWM2_SetCompare(127);//PA1
	  Tim2_PWM3_SetCompare(0);//PA2
	}
	else if(s1 == 1 && n1 == 0 && time2_init_i >= 2005670 && time2_init_i <= 2005770)//侧方帮助刹车2
	{
		Tim2_PWM2_SetCompare(0);//PA1
	  Tim2_PWM3_SetCompare(70);//PA2
	}
	else if(s1 == 1 && n1 == 0 && time2_init_i >= 2010430)//侧方出库
	{
		Tim2_PWM2_SetCompare(0);//PA1
		Tim2_PWM3_SetCompare(80);//PA2
	}
	else if(s1 == 0 && n1 == 1 && time2_init_i >= 2014100 && time2_init_i <= 2014500)//侧方帮助刹车3
	{
		Tim2_PWM2_SetCompare(90);//PA1
	  Tim2_PWM3_SetCompare(0);//PA2
	}
	else if(s1 == 0 && n1 == 1)//反转
	{
		Tim2_PWM2_SetCompare(128);//PA1
	  Tim2_PWM3_SetCompare(0);//PA2
	}
	else if(s1 == 1 && n1 == 0)  //正转
	{
		Tim2_PWM2_SetCompare(0);//PA1
	  Tim2_PWM3_SetCompare(95);//PA2
	}
	else  //不转
	{
		Tim2_PWM2_SetCompare(0);//PA1
	  Tim2_PWM3_SetCompare(0);//PA2
	}
}

void Motor2_Control(void)
{
	if(s2 == 0 && n2 == 1 && time2_init_i <= 1000660 && time2_init_i >= 1000420)  //倒车帮助刹车1
	{
	  Tim3_PWM3_SetCompare(0);//PB0
		Tim3_PWM2_SetCompare(90);//PA7
	}
	else if(s2 == 1 && n2 == 0 && time2_init_i >= 1005020 && time2_init_i <= 1005230)//倒车帮助刹车2
	{
		Tim3_PWM2_SetCompare(0);//PA7
		Tim3_PWM3_SetCompare(100);//PB0
	}
	else if(s2 == 1 && n2 == 0 && time2_init_i >= 1010170 && time2_init_i <= 1012900)//倒车出库1011740
	{
		Tim3_PWM2_SetCompare(0);//PA7
		Tim3_PWM3_SetCompare(80);//PB0
	}
	else if(s2 == 0 && n2 == 1 && time2_init_i >= 2000300 && time2_init_i <= 2000450)//侧方帮助刹车1
	{
		Tim3_PWM3_SetCompare(0);//PB0
		Tim3_PWM2_SetCompare(50);//PA7
	}
	else if(s2 == 0 && n2 == 1 && time2_init_i >= 2004750 && time2_init_i <= 2005670)//侧方入库
	{
		Tim3_PWM2_SetCompare(127);//PA7
	  Tim3_PWM3_SetCompare(0);//PB0
	}
	else if(s2 == 1 && n2 == 0 && time2_init_i >= 2005670 && time2_init_i <= 2005770)//侧方帮助刹车2
	{
		Tim3_PWM2_SetCompare(0);//PA7
		Tim3_PWM3_SetCompare(70);//PB0
	}
	else if(s2 == 1 && n2 == 0 && time2_init_i >= 2010430)//侧方出库
	{
		Tim3_PWM2_SetCompare(0);//PA7
		Tim3_PWM3_SetCompare(80);//PB0
	}
	else if(s2 == 0 && n2 == 1 && time2_init_i >= 2014100 && time2_init_i <= 2014500)//侧方帮助刹车3
	{
		Tim3_PWM3_SetCompare(0);//PB0
		Tim3_PWM2_SetCompare(90);//PA7
	}
	else if(s2 == 0 && n2 == 1)//反转
	{
		Tim3_PWM2_SetCompare(128);//PA7
	  Tim3_PWM3_SetCompare(0);//PB0
	}
	else if(s2 == 1 && n2 == 0)  //正转
	{
		Tim3_PWM2_SetCompare(0);//PA7
	  Tim3_PWM3_SetCompare(95);//PB0
	}
	else  //不转
	{
		Tim3_PWM2_SetCompare(0);//PA7
	  Tim3_PWM3_SetCompare(0);//PB0
	}
}

void Motor_Control(void)
{
	Motor1_Control();
  Motor2_Control();
}
