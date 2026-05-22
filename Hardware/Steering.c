#include "stm32f10x.h"
#include "string.h"
#include "PWM.h"
#include "Serial.h"
#include "Delay.h"
#include "Motor.h"
#include "Steering.h"
#include "LED.h"

extern u8 s1;
extern u8 n1;
extern u8 s2;
extern u8 n2;
extern u32 time2_init_i;
u8 lable1 = 0;


void Packing1(void)//侧方停车
{
	if(time2_init_i >= 2000150)
		{
			  s1 = 0;
			  n1 = 1;
			  s2 = 0;
			  n2 = 1;
			if(time2_init_i >= 2000450)
			{
				s1 = 0;
				n1 = 0;
				s2 = 0;
				n2 = 0;
			}
			//入库********************************************************************//
			if(time2_init_i >= 2003500)
			{
				Tim5_PWM4_SetCompare(ST_R);//右打死
				s1 = 0;
				n1 = 1;
				s2 = 0;
				n2 = 1;
			}
			if(time2_init_i >= 2004750)//回正
			{
				Tim5_PWM4_SetCompare(ST_MID);
			}
			if(time2_init_i >= 2005020)//左打死
			{
				Tim5_PWM4_SetCompare(ST_L);
			}
			if(time2_init_i >= 2005670)//回正
			{
				Tim5_PWM4_SetCompare(ST_MID);
				s1 = 1;
				n1 = 0;
				s2 = 1;
				n2 = 0;
			}
			if(time2_init_i >= 2005770)//回正
			{
				s1 = 0;
				n1 = 0;
				s2 = 0;
				n2 = 0;
			}
			//出库********************************************************************//
			if(time2_init_i >= 2010430)
			{
				Tim5_PWM4_SetCompare(ST_L-40);//左打死
				s1 = 1;
				n1 = 0;
				s2 = 1;
				n2 = 0;
			}
			if(time2_init_i >= 2012350)
			{
				Tim5_PWM4_SetCompare(1350);//偏右打角
			}
			
			if(time2_init_i >= 2014100)//3700
			{
				Tim5_PWM4_SetCompare(ST_MID);//回正
				s1 = 0;
				n1 = 1;
				s2 = 0;
				n2 = 1;
			}
			if(time2_init_i >= 2014500)
			{
				time2_init_i = 0;
				s1 = 0;
				n1 = 0;
				s2 = 0;
				n2 = 0;
				lable1 = 0;
			}
			Motor_Control();
		}
}

void Packing2(void)//倒车入库
{
	if(time2_init_i >= 1000500 && time2_init_i <= 2000000)
		{
			  s1 = 0;
				n1 = 1;
				s2 = 0;
				n2 = 1;
			if(time2_init_i >= 1000660)
			{
				s1 = 0;
				n1 = 0;
				s2 = 0;
				n2 = 0;
			}
			//入库********************************************************************//
		  if(time2_init_i >= 1003130)
			{
				Tim5_PWM4_SetCompare(ST_R);//右打死
				s1 = 0;
				n1 = 1;
				s2 = 0;
				n2 = 1;
			}
			if(time2_init_i >= 1004890)//回正
			{
				Tim5_PWM4_SetCompare(ST_MID);
			}
			if(time2_init_i >= 1005030)//开始停车
			{
				//Tim5_PWM4_SetCompare(ST_MID);
				s1 = 1;
				n1 = 0;
				s2 = 1;
				n2 = 0;
			}
			if(time2_init_i >= 1005230)
			{
				s1 = 0;
				n1 = 0;
				s2 = 0;
				n2 = 0;
			}
			//出库********************************************************************//
			if(time2_init_i >= 1010170)//1011950
			{
				s1 = 1;
				n1 = 0;
				s2 = 1;
				n2 = 0;
			}
			if(time2_init_i >= 1011070)//右打死1012250
			{
				Tim5_PWM4_SetCompare(ST_R);
			}
			if(time2_init_i >= 1012900)//回正1013430
			{
				Tim5_PWM4_SetCompare(ST_MID+3);
//				time2_init_i = 0;
//				lable1 = 2;
			}
			if(time2_init_i >= 1014440)
			{
				time2_init_i = 0;
				lable1 = 2;
			}
			Motor_Control();
		}
}

void Steering_Control(void)
{
	if (Serial_RxFlag == 1)
		{
			if((strcmp(Serial_RxPacket, "1") == 0) && (lable1 ==2))	
			{
				time2_init_i = 2000000;
				LED1_OFF();
				lable1 = 3;
			}
			else if ((strcmp(Serial_RxPacket, "1") == 0) && (lable1 ==0))
			{
				time2_init_i = 1000000;
				LED1_ON();
				lable1 = 1;
			}
			else
			{
				Serial_SendString("ERROR_COMMAND\r\n");
			}
			
			Serial_RxFlag = 0;
		}
}

