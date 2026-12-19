#include "sht3.h"
#include "i2c.h"
#include "OLED.h"


//CRC8校验
static uint8_t SHT3X_CRC8(uint8_t *data)
{
    uint8_t crc = 0xFF;
    uint8_t i;
    uint8_t j;

    //对两个字节进行校验
    for(i = 0; i < 2; i++)
    {
        crc = crc ^ data[i];

        //每个字节有8位
        for(j = 0; j < 8; j++)
        {
            //判断最高位是否为1
            if(crc & 0x80)
            {
                crc = (crc << 1) ^ 0x31;
            }
            else
            {
                crc = crc << 1;
            }
        }
    }

    return crc;
}


//读取温湿度
HAL_StatusTypeDef SHT3X_Read(float *temp, float *humi)
{
    uint8_t cmd[2] = {0x24, 0x00};

    uint8_t data[6];

    uint16_t raw_temp;
    uint16_t raw_humi;

    //发送测量指令
    if(HAL_I2C_Master_Transmit(&hi2c1, SHT30_ADDRESS,cmd, 2, 100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    //等待测量完成
    HAL_Delay(15);

    //读取6个字节
    if(HAL_I2C_Master_Receive(&hi2c1, SHT30_ADDRESS,data, 6, 100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    //温度CRC校验
    if(SHT3X_CRC8(&data[0]) != data[2])
    {
        return HAL_ERROR;
    }

    //湿度CRC校验
    if(SHT3X_CRC8(&data[3]) != data[5])
    {
        return HAL_ERROR;
    }

    //合并温度数据
    raw_temp = data[0] * 256 + data[1];

    //合并湿度数据
    raw_humi = data[3] * 256 + data[4];

    //计算实际温度
    *temp = -45.0f + 175.0f * raw_temp / 65535.0f;

    //计算实际湿度
    *humi = 100.0f * raw_humi / 65535.0f;

    return HAL_OK;
}


//显示温湿度
void SHT3X_Display(void)
{
    static uint32_t last_tick = 0;

    float temp;
    float humi;

    int16_t temperature;
    uint16_t humidity;

    //每1秒采集一次
    if(HAL_GetTick() - last_tick < 1000)
    {
        return;
    }

    last_tick = HAL_GetTick();

    //读取温湿度
    if(SHT3X_Read(&temp, &humi) != HAL_OK)
    {
        OLED_ShowString(3, 1, "SHT30 Error     ");
        return;
    }

    //温度四舍五入
    if(temp >= 0)
    {
        temperature = temp + 0.5f;
    }
    else
    {
        temperature = temp - 0.5f;
    }

    //湿度四舍五入
    humidity = humi + 0.5f;

    //OLED显示
    OLED_BeginUpdate();

    OLED_ShowString(3, 1, "                ");

    OLED_ShowString(3, 1, "T:");

    OLED_ShowSignedNum(3, 3, temperature,temperature >= 100 ? 3 : 2);

    OLED_ShowString(3, 7, "C");

    OLED_ShowString(3, 9, "H:");

    OLED_ShowNum(3, 11, humidity,humidity == 100 ? 3 : 2);

    OLED_ShowString(3, 14, "%");

    OLED_EndUpdate();
}







