#include "key.h"

uint8_t key_scan_long_k1(void)
{
    static GPIO_PinState last_raw_k1 = GPIO_PIN_SET;
	//上一次读到的原始引脚电平
    static GPIO_PinState stable_raw_k1 = GPIO_PIN_SET;
	//消抖确认后的稳定电平
    static uint32_t last_time_k1 = 0;
	//电平发生跳变的时间戳
    static uint32_t press_time_k1 = 0;
	//按键稳定按下那一刻的时间戳

    uint32_t now_time_k1 = HAL_GetTick();
    GPIO_PinState raw_k1 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);

    if(raw_k1 != last_raw_k1)
    {
		//电平发生变化，更新“上一次原始电平”
        last_raw_k1 = raw_k1;
		//记录这次跳变发生的时刻，消抖计时从这一刻重新开始
        last_time_k1 = now_time_k1;
    }

    if(raw_k1 != stable_raw_k1 && ((now_time_k1 - last_time_k1) >= 20U))
    {
		//满足消抖，更新稳定电平，代表这个状态是真实有效的
        stable_raw_k1 = raw_k1;
        if(stable_raw_k1 == GPIO_PIN_RESET)
        {
            //稳定按下
            press_time_k1 = now_time_k1;
        }
        else
        {
            //松开，判断长短按
            if((now_time_k1 - press_time_k1) >= 500U)
            {
                return 2; //长按
            }
            else
            {
                return 1; //短按
            }
        }
    }
    return 0;
}




//k2


uint8_t key_scan_long_k2(void)
{
    static GPIO_PinState last_raw_k2 = GPIO_PIN_SET;
	//上一次读到的原始引脚电平
    static GPIO_PinState stable_raw_k2 = GPIO_PIN_SET;
	//消抖确认后的稳定电平
    static uint32_t last_time_k2 = 0;
	//电平发生跳变的时间戳
    static uint32_t press_time_k2 = 0;
	//按键稳定按下那一刻的时间戳

    uint32_t now_time_k2 = HAL_GetTick();
    GPIO_PinState raw_k2 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);

    if(raw_k2 != last_raw_k2)
    {
		//电平发生变化，更新“上一次原始电平”
        last_raw_k2 = raw_k2;
		//记录这次跳变发生的时刻，消抖计时从这一刻重新开始
        last_time_k2 = now_time_k2;
    }

    if(raw_k2 != stable_raw_k2 && ((now_time_k2 - last_time_k2) >= 20U))
    {
		//满足消抖，更新稳定电平，代表这个状态是真实有效的
        stable_raw_k2 = raw_k2;
        if(stable_raw_k2 == GPIO_PIN_RESET)
        {
            //稳定按下
            press_time_k2 = now_time_k2;
        }
        else
        {
            //松开，判断长短按
            if((now_time_k2 - press_time_k2) >= 500U)
            {
                return 2; //长按
            }
            else
            {
                return 1; //短按
            }
        }
    }
    return 0;
}






//k3


uint8_t key_scan_long_k3(void)
{
    static GPIO_PinState last_raw_k3 = GPIO_PIN_SET;
	//上一次读到的原始引脚电平
    static GPIO_PinState stable_raw_k3 = GPIO_PIN_SET;
	//消抖确认后的稳定电平
    static uint32_t last_time_k3 = 0;
	//电平发生跳变的时间戳
    static uint32_t press_time_k3 = 0;
	//按键稳定按下那一刻的时间戳

    uint32_t now_time_k3 = HAL_GetTick();
    GPIO_PinState raw_k3 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12);

    if(raw_k3 != last_raw_k3)
    {
		//电平发生变化，更新“上一次原始电平”
        last_raw_k3 = raw_k3;
		//记录这次跳变发生的时刻，消抖计时从这一刻重新开始
        last_time_k3 = now_time_k3;
    }

    if(raw_k3 != stable_raw_k3 && ((now_time_k3 - last_time_k3) >= 20U))
    {
		//满足消抖，更新稳定电平，代表这个状态是真实有效的
        stable_raw_k3 = raw_k3;
        if(stable_raw_k3 == GPIO_PIN_RESET)
        {
            //稳定按下
            press_time_k3 = now_time_k3;
        }
        else
        {
            //松开，判断长短按
            if((now_time_k3 - press_time_k3) >= 500U)
            {
                return 2; //长按
            }
            else
            {
                return 1; //短按
            }
        }
    }
    return 0;
}
