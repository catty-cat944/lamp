#include "mode_time.h"
#include <string.h>

void Time_Display_OnLine4(I2C_HandleTypeDef *hi2c)
{
    DS3231_time rtc_time;
    HAL_StatusTypeDef ret = DS3231_Gettime(&rtc_time);

	
	
	
    if(ret != HAL_OK)
    {
        // I2C∂¡»° ß∞‹£¨œ‘ æ--:--
        OLED_ShowString(4, 1, "--:--");
        return;
    }

    char time_buf[9]; // "hh:mm:ss\0"
    time_buf[0] = (rtc_time.hour / 10) + '0';
    time_buf[1] = (rtc_time.hour % 10) + '0';
    time_buf[2] = ':';
    time_buf[3] = (rtc_time.min / 10) + '0';
    time_buf[4] = (rtc_time.min % 10) + '0';
    time_buf[5] = ':';
    time_buf[6] = (rtc_time.sec / 10) + '0';
    time_buf[7] = (rtc_time.sec % 10) + '0';
    time_buf[8] = '\0';

    OLED_ShowString(4, 1, time_buf);
}
