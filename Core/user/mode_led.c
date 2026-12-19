#include "mode_led.h"
#include "oled.h"
#include "led_pwm.h"

//根据ccr大小返回亮度等级
static uint8_t get_level(uint16_t ccr)
{
    if(ccr == 200U)  return 1U;
    if(ccr == 400U)  return 2U;
    if(ccr == 600U)  return 3U;
    if(ccr == 800U)  return 4U;
    if(ccr == 1000U) return 5U;
    return 0U;
}

//保存上一次led状态和档位,判断是否需要刷新屏幕

static uint8_t display_initialized = 0;
static uint8_t last_level_k1 = 0;
static uint8_t last_level_k2 = 0;
static uint8_t last_state_k1 = 0;
static uint8_t last_state_k2 = 0;




void Mode_LED( void )
{
uint8_t key_val_k1=key_scan_long_k1 ();
	  
	  if(key_val_k1 ==2U)
	  {
		if(LED_GetState_k1()==LED_OFF_k1 )
		{
			LED_TurnOn_k1 ();
		}
		else
		{
			LED_TurnOff_k1 ();
		}
	  }
	  else if(key_val_k1 ==1U)
	  {
		LED_Cycle_k1();
	  }
	  //k2
	  
	    uint8_t key_val_k2=key_scan_long_k2();
	  
	  if(key_val_k2 ==2U)
	  {
		if(LED_GetState_k2()==LED_OFF_k2 )
		{
			LED_TurnOn_k2 ();
		}
		else
		{
			LED_TurnOff_k2 ();
		}
	  }
	  else if(key_val_k2 ==1U)
	  {
		LED_Cycle_k2();
	  }

	  
	  
	  uint16_t ccr_k1 = get_ccr_k1();
      uint16_t ccr_k2 = get_ccr_k2();
      uint8_t level_k1 = get_level(ccr_k1);
      uint8_t level_k2 = get_level(ccr_k2);
      uint8_t state_k1 = (LED_GetState_k1() == LED_ON_k1) ? 1 : 0;
      uint8_t state_k2 = (LED_GetState_k2() == LED_ON_k2) ? 1 : 0;

	  
      if (!display_initialized ||level_k1 != last_level_k1 || level_k2 != last_level_k2 || state_k1 != last_state_k1 || state_k2 != last_state_k2)
      {
          OLED_BeginUpdate();
          if (!display_initialized || state_k1 != last_state_k1 ||level_k1 != last_level_k1)
          {
              OLED_ShowString(1, 1, state_k1 ? "warm" : "warm off");
              if (state_k1) 
			  {
				  //无法清除已有,会出现warm 1ff这种现象,解决方法再加两个空格?有些冗余,后续可优化逻辑
				OLED_ShowString(1, 1,"warm    ");
				  //测试
				OLED_ShowNum(1, 6, level_k1, 1);

			  }
			  
          }
          if (!display_initialized || state_k2 != last_state_k2 ||level_k2 != last_level_k2)
          {
              OLED_ShowString(2, 1, state_k2 ? "cold" : "cold off");
              if (state_k2) 
			  {

				OLED_ShowString(2, 1,"cold    ");
				  
				OLED_ShowNum(2, 6, level_k2, 1);
			  }
          }
          OLED_EndUpdate();
          display_initialized = 1U;
          last_level_k1 = level_k1;
          last_level_k2 = level_k2;
          last_state_k1 = state_k1;
          last_state_k2 = state_k2;
      }
}
