#ifndef __LED_PWM_H
#define __LED_PWM_H

#include "stm32f1xx_hal.h"

typedef enum
{
	LED_OFF_k1=0,
	LED_ON_k1
}LED_State_k1;
void LED_PWM_Init_k1(void);
void LED_Bright_k1(uint16_t ccr_val_k1);
void LED_TurnOn_k1(void);
void LED_TurnOff_k1(void);
void LED_Cycle_k1(void);
LED_State_k1 LED_GetState_k1(void );





typedef enum
{
	LED_OFF_k2=0,
	LED_ON_k2
}LED_State_k2;
void LED_PWM_Init_k2(void);
void LED_Bright_k2(uint16_t ccr_val_k2);
void LED_TurnOn_k2(void);
void LED_TurnOff_k2(void);
void LED_Cycle_k2(void);
LED_State_k2 LED_GetState_k2(void );


uint16_t get_ccr_k1(void);
uint16_t get_ccr_k2(void);

#endif
