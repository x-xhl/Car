#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "PWM.h"
#include "Motor.h"
#include "Key.h"
#include "Serial.h"
#include "Steering.h"
#include "string.h"
#include "LED.h"

int main(void)
{
	LED_Init();
  Key_Init();
	Tim_Init();
	//NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	Serial_Init();
	Tim5_PWM4_SetCompare(ST_MID);
	while (1)
	{
    Key_Control();
		Motor_Control();
		Packing1();
		Packing2();
		Steering_Control();
	}
}
