#ifndef __PWM_H
#define __PWM_H


//驱动1
void Tim2_Init(u16 arr,u16 psc);
void Tim2_PWM2_Init(void);
void Tim2_PWM2_SetCompare(uint16_t Compare);//PA1正转
void Tim2_PWM3_Init(void);
void Tim2_PWM3_SetCompare(uint16_t Compare);//PA2反转
//驱动2
void Tim3_Init(u16 arr,u16 psc);
void Tim3_PWM2_Init(void);
void Tim3_PWM2_SetCompare(uint16_t Compare);//PA7
void Tim3_PWM3_Init(void);
void Tim3_PWM3_SetCompare(uint16_t Compare);//PB0
//编码器1
void Tim4_Init(u16 arr,u16 psc);
void Tim4_PWM1_Init(void);
void Tim4_PWM1_SetCompare(uint16_t Compare);//PB6
void Tim4_PWM2_Init(void);
void Tim4_PWM2_SetCompare(uint16_t Compare);//PB7
//舵机
void Tim5_Init(u16 arr,u16 psc);
void Tim5_PWM4_Init(void);//PA3
void Tim5_PWM4_SetCompare(uint16_t Compare);
//编码器2
void Tim8_Init(u16 arr,u16 psc);
void Tim8_PWM1_Init(void);//PC6
void Tim8_PWM1_SetCompare(uint16_t Compare);
void Tim8_PWM2_Init(void);//PC7
void Tim8_PWM2_SetCompare(uint16_t Compare);

void Tim_Init(void);

#endif
