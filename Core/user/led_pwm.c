#include "led_pwm.h"
#include "tim.h"

static LED_State_k1 g_LED_State_k1 =LED_OFF_k1 ;
static uint16_t g_cur_ccr_k1=200U;

void LED_PWM_Init_k1(void)
{
	HAL_TIM_PWM_Start (&htim2,TIM_CHANNEL_1);
	LED_TurnOff_k1 ();
}


void LED_TurnOff_k1(void )
{
	g_LED_State_k1 =LED_OFF_k1 ;
	__HAL_TIM_SET_COMPARE (&htim2 ,TIM_CHANNEL_1 ,0U);
}

void LED_TurnOn_k1(void )
{
	g_LED_State_k1 =LED_ON_k1 ;
	g_cur_ccr_k1 =200U;
	__HAL_TIM_SET_COMPARE (&htim2 ,TIM_CHANNEL_1 ,g_cur_ccr_k1);

}
//·ÀÖ¹Òç³ö
void LED_Bright_k1(uint16_t ccr_val_k1)
{
	if(ccr_val_k1 >1000U)
	{
		ccr_val_k1 =1000U;
	}
	g_cur_ccr_k1 =ccr_val_k1 ;
	__HAL_TIM_SET_COMPARE (&htim2 ,TIM_CHANNEL_1 ,g_cur_ccr_k1);
}

void LED_Cycle_k1(void )
{
	if(g_LED_State_k1 ==LED_ON_k1 )
	{
		switch (g_cur_ccr_k1 )
		{
			case 200U:
				LED_Bright_k1 (400U);
				break;
			case 400U:
				LED_Bright_k1 (600U);
				break;
			case 600U:
				LED_Bright_k1 (800U);
				break;
			case 800U:
				LED_Bright_k1 (1000U);
				break;
			case 1000U:
				LED_Bright_k1 (200U);
				break;
			default :
				LED_Bright_k1 (200U);
				break;
		
		}
	
	}



}
LED_State_k1 LED_GetState_k1(void)
{
    return g_LED_State_k1;
}

















static LED_State_k2 g_LED_State_k2 =LED_OFF_k2 ;
static uint16_t g_cur_ccr_k2=200U;

void LED_PWM_Init_k2(void)
{
	HAL_TIM_PWM_Start (&htim2,TIM_CHANNEL_2);
	LED_TurnOff_k2 ();
}


void LED_TurnOff_k2(void )
{
	g_LED_State_k2 =LED_OFF_k2 ;
	__HAL_TIM_SET_COMPARE (&htim2 ,TIM_CHANNEL_2 ,0U);
}

void LED_TurnOn_k2(void )
{
	g_LED_State_k2 =LED_ON_k2 ;
	g_cur_ccr_k2 =200U;
	__HAL_TIM_SET_COMPARE (&htim2 ,TIM_CHANNEL_2 ,g_cur_ccr_k2);

}
//·ÀÖ¹Òç³ö
void LED_Bright_k2(uint16_t ccr_val_k2)
{
	if(ccr_val_k2 >1000U)
	{
		ccr_val_k2 =1000U;
	}
	g_cur_ccr_k2 =ccr_val_k2 ;
	__HAL_TIM_SET_COMPARE (&htim2 ,TIM_CHANNEL_2 ,g_cur_ccr_k2);
}

void LED_Cycle_k2(void )
{
	if(g_LED_State_k2 ==LED_ON_k2 )
	{
		switch (g_cur_ccr_k2 )
		{
			case 200U:
				LED_Bright_k2 (400U);
				break;
			case 400U:
				LED_Bright_k2 (600U);
				break;
			case 600U:
				LED_Bright_k2 (800U);
				break;
			case 800U:
				LED_Bright_k2 (1000U);
				break;
			case 1000U:
				LED_Bright_k2 (200U);
				break;
			default :
				LED_Bright_k2 (200U);
				break;
		
		}
	
	}



}
LED_State_k2 LED_GetState_k2(void)
{
    return g_LED_State_k2;
}








uint16_t get_ccr_k1(void)
{
    return g_cur_ccr_k1;
}
uint16_t get_ccr_k2(void)
{
    return g_cur_ccr_k2;
}
