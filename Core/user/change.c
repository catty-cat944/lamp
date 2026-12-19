#include "change.h"
#include "adc.h"
#include "key.h"
#include "ds3231.h"
#include "i2c.h"
#include "OLED.h"
#include "mode_time.h"

static uint8_t run_mode = MODE_NORMAL;
static DS3231_time tptime = {0};


//读取电位器ADC
uint16_t ADC_Read(void)
{
    uint16_t value = 0x1000U;

    if(HAL_ADC_Start(&hadc1) != HAL_OK)
    {
        return 0x1000U;
    }

    if(HAL_ADC_PollForConversion(&hadc1, 10U) == HAL_OK)
    {
        value = HAL_ADC_GetValue(&hadc1);
    }

    HAL_ADC_Stop(&hadc1);

    return value;
}


//电位器调整时间
void Time_set(void)
{
    static uint32_t last_tick = 0;

    uint8_t key = key_scan_long_k3();
    uint16_t value;

    //长按K3取消设置
    if(key == 2U)
    {
        run_mode = MODE_NORMAL;
        OLED_ShowString(4, 10, "   ");
    }

    //短按K3切换模式
    if(key == 1U)
    {
        if(run_mode == MODE_NORMAL)
        {
            //读取当前时间
            if(DS3231_Gettime(&tptime) != HAL_OK)
            {
                return;
            }

            run_mode = MODE_HOUR;
            tptime.sec = 0;
        }
        else if(run_mode == MODE_HOUR)
        {
            run_mode = MODE_MINUTE;
        }
        else if(run_mode == MODE_MINUTE)
        {
            //保存时间
            if(DS3231_Settime(&tptime) == HAL_OK)
            {
                run_mode = MODE_NORMAL;
                OLED_ShowString(4, 10, "   ");
            }
            else
            {
                OLED_ShowString(4, 10, "ERR");
                return;
            }
        }
    }

    //正常模式显示实时时间
    if(run_mode == MODE_NORMAL)
    {
        Time_Display_OnLine4(&hi2c1);
        return;
    }

    //每50ms读取一次电位器，切换模式时立即刷新
    if(key == 0U && HAL_GetTick() - last_tick < 50U)
    {
        return;
    }

    last_tick = HAL_GetTick();

    value = ADC_Read();

	//ceshi
    OLED_ShowNum(4, 12, value, 4);
    //ADC读取失败
    if(value == 0x1000U)
    {
        return;
    }

    //调整小时
    if(run_mode == MODE_HOUR)
    {
        tptime.hour = (uint32_t)value * 24U / 4096U;
    }
    //调整分钟
    else if(run_mode == MODE_MINUTE)
    {
        tptime.min = (uint32_t)value * 60U / 4096U;
    }

    //显示正在调整的时间
    OLED_BeginUpdate();

    OLED_ShowNum(4, 1, tptime.hour, 2);
    OLED_ShowString(4, 3, ":");
    OLED_ShowNum(4, 4, tptime.min, 2);
    OLED_ShowString(4, 6, ":00");

    if(run_mode == MODE_HOUR)
    {
        OLED_ShowString(4, 10, "H");
    }
    else
    {
        OLED_ShowString(4, 10, "M");
    }

    OLED_EndUpdate();
}


