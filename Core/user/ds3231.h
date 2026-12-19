#ifndef DS3231_H
#define DS3231_H

#include "main.h"

//DS3231设备地址
#define DS3231_ADDRESS (0x68 << 1)

//时间结构体
typedef struct
{
    uint8_t hour;
    uint8_t min;
    uint8_t sec;
}DS3231_time;

//读取时间
HAL_StatusTypeDef DS3231_Gettime(DS3231_time *time);

//设置时间
HAL_StatusTypeDef DS3231_Settime(DS3231_time *time);

#endif