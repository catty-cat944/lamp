#include "ds3231.h"
#include "i2c.h"


//十进制转BCD
static uint8_t BinToBCD(uint8_t value)
{
    return (value / 10) * 16 + value % 10;
}


//BCD转十进制
static uint8_t BCDToBin(uint8_t value)
{
    return (value / 16) * 10 + value % 16;
}


//读取时间
HAL_StatusTypeDef DS3231_Gettime(DS3231_time *time)
{
    uint8_t data[3];

    //从0x00寄存器开始读取3个字节
    if(HAL_I2C_Mem_Read(&hi2c1, DS3231_ADDRESS,0x00, I2C_MEMADD_SIZE_8BIT,data, 3, 100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    //仅支持24小时制
    if(data[2] & 0x40)
    {
        return HAL_ERROR;
    }

    //BCD转十进制
    time->sec  = BCDToBin(data[0]);
    time->min  = BCDToBin(data[1]);
    time->hour = BCDToBin(data[2]);

    return HAL_OK;
}


//设置时间
HAL_StatusTypeDef DS3231_Settime(DS3231_time *time)
{
    uint8_t data[3];

    //判断时间是否越界
    if(time->hour > 23 || time->min > 59 || time->sec > 59)
    {
        return HAL_ERROR;
    }

    //十进制转BCD
    data[0] = BinToBCD(time->sec);
    data[1] = BinToBCD(time->min);
    data[2] = BinToBCD(time->hour);

    //从0x00寄存器开始写入3个字节
    return HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDRESS,0x00, I2C_MEMADD_SIZE_8BIT,data, 3, 100);
}